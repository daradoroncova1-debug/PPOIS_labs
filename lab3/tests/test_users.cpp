// Модульные тесты для иерархии User: Customer, Seller, Admin, Manager, WarehouseStaff, DeliveryAgent, CustomerServiceAgent.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Address makeAddr(const std::string& code) {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode(code, "BY", "NNNNNN"),
                   GPSPosition(53.9, 27.56, 5.0, 0));
}

static PhysicalProduct* makeProduct() {
    auto* p = new PhysicalProduct();
    p->setId("P1");
    p->setName("Keyboard");
    p->setPrice(Money(5000, "USD", 2));
    p->setInStock(10);
    p->setWeightGrams(800);
    return p;
}

static Cart* makeCartWithItem() {
    auto* cart = new Cart();
    cart->setCurrency("USD");
    auto* p = makeProduct();
    cart->addItem(p, 1);
    return cart;
}

// ---------------------------------------------------------------------------
// User (abstract) — тестируется через Customer
// ---------------------------------------------------------------------------
TEST_CASE("User via Customer: authentication and profile", "[users][user]") {
    Customer c;
    c.setId("C-1");
    c.setEmail("c@example.com");
    c.setFirstName("Ivan");
    c.setLastName("Petrov");
    c.setAddress(makeAddr("220001"));
    c.setActive(true);

    SECTION("authenticate succeeds with matching password") {
        c.setPasswordHash("hash:secret");
        REQUIRE(c.authenticate("secret"));
    }
    SECTION("authenticate fails on wrong password") {
        c.setPasswordHash("hash:secret");
        REQUIRE_FALSE(c.authenticate("wrong"));
    }
    SECTION("authenticate throws on empty password") {
        REQUIRE_THROWS_AS(c.authenticate(""), InvalidCredentialsException);
    }
    SECTION("changePassword throws on wrong old password") {
        c.setPasswordHash("hash:secret");
        REQUIRE_THROWS_AS(c.changePassword("bad", "newpwd1"), InvalidCredentialsException);
    }
    SECTION("changePassword throws on too short new password") {
        c.setPasswordHash("hash:secret");
        REQUIRE_THROWS_AS(c.changePassword("secret", "abc"), InvalidCredentialsException);
    }
    SECTION("changePassword updates hash on success") {
        c.setPasswordHash("hash:secret");
        c.changePassword("secret", "newpwd1");
        REQUIRE(c.getPasswordHash() == "hash:newpwd1");
        REQUIRE(c.authenticate("newpwd1"));
    }
    SECTION("updateProfile accepts valid address") {
        c.updateProfile(makeAddr("220002"));
        REQUIRE(c.getAddress().getCity() == "Minsk");
    }
    SECTION("updateProfile rejects invalid address") {
        Address bad;
        bad.setCountry(""); bad.setCity("");
        REQUIRE_THROWS_AS(c.updateProfile(bad), InvalidAddressException);
    }
    SECTION("deactivate sets active flag to false") {
        c.setActive(true);
        c.deactivate();
        REQUIRE_FALSE(c.getActive());
    }
    SECTION("getFullName concatenates first and last") {
        REQUIRE(c.getFullName() == "Ivan Petrov");
    }
}

// ---------------------------------------------------------------------------
// Customer
// ---------------------------------------------------------------------------
TEST_CASE("Customer behaviours", "[users][customer]") {
    Customer c;
    c.setId("C-1");
    c.setFirstName("Anna");
    c.setLastName("Kozlova");
    c.setDefaultShippingAddress(makeAddr("220001"));

    SECTION("placeOrder happy path returns Order") {
        auto* cart = makeCartWithItem();
        Order* o = c.placeOrder(cart);
        REQUIRE(o != nullptr);
        REQUIRE_FALSE(o->getId().empty());
        REQUIRE(c.viewOrders().size() == 1);
    }
    SECTION("placeOrder throws on null cart") {
        REQUIRE_THROWS_AS(c.placeOrder(nullptr), ECommerceException);
    }
    SECTION("placeOrder throws on empty cart") {
        auto* cart = new Cart();
        cart->setCurrency("USD");
        REQUIRE_THROWS_AS(c.placeOrder(cart), CartEmptyException);
    }
    SECTION("addToWishlist appends product") {
        c.addToWishlist(makeProduct());
        REQUIRE(c.getWishlist().size() == 1);
    }
    SECTION("addToWishlist throws on null") {
        REQUIRE_THROWS_AS(c.addToWishlist(nullptr), ProductNotFoundException);
    }
    SECTION("earnPoints accumulates from amount / 100") {
        c.earnPoints(500);
        REQUIRE(c.getLoyaltyPoints() == 5);
    }
    SECTION("earnPoints throws on negative amount") {
        REQUIRE_THROWS_AS(c.earnPoints(-1), ECommerceException);
    }
    SECTION("redeemPoints decreases balance") {
        c.earnPoints(1000);
        REQUIRE(c.redeemPoints(5) == 5);
        REQUIRE(c.getLoyaltyPoints() == 5);
    }
    SECTION("redeemPoints throws when insufficient") {
        c.earnPoints(100);
        REQUIRE_THROWS_AS(c.redeemPoints(5), InsufficientFundsException);
    }
    SECTION("redeemPoints throws on non-positive qty") {
        REQUIRE_THROWS_AS(c.redeemPoints(0), ECommerceException);
        REQUIRE_THROWS_AS(c.redeemPoints(-1), ECommerceException);
    }
    SECTION("viewOrders returns the history vector") {
        auto* cart = makeCartWithItem();
        c.placeOrder(cart);
        REQUIRE_FALSE(c.viewOrders().empty());
    }
}

// ---------------------------------------------------------------------------
// Seller
// ---------------------------------------------------------------------------
TEST_CASE("Seller behaviours", "[users][seller]") {
    Seller s;
    s.setId("S-1");
    s.setStoreName("Best Store");
    s.setTotalSales(150000);

    SECTION("addProduct appends") {
        s.addProduct(makeProduct());
        REQUIRE(s.getProducts().size() == 1);
    }
    SECTION("addProduct throws on null") {
        REQUIRE_THROWS_AS(s.addProduct(nullptr), ProductNotFoundException);
    }
    SECTION("updateProduct replaces existing by id") {
        auto* p1 = makeProduct();
        s.addProduct(p1);
        auto* p2 = makeProduct();
        p2->setName("Updated Keyboard");
        s.updateProduct("P1", p2);
        REQUIRE(s.getProducts()[0]->getName() == "Updated Keyboard");
    }
    SECTION("updateProduct throws on null") {
        REQUIRE_THROWS_AS(s.updateProduct("P1", nullptr), ProductNotFoundException);
    }
    SECTION("updateProduct throws when product not found") {
        REQUIRE_THROWS_AS(s.updateProduct("missing", makeProduct()), ProductNotFoundException);
    }
    SECTION("removeProduct removes by id") {
        s.addProduct(makeProduct());
        s.removeProduct("P1");
        REQUIRE(s.getProducts().empty());
    }
    SECTION("removeProduct throws when not found") {
        REQUIRE_THROWS_AS(s.removeProduct("missing"), ProductNotFoundException);
    }
    SECTION("calculateRevenue returns total sales") {
        REQUIRE(s.calculateRevenue() == 150000);
    }
    SECTION("respondToReview accepts non-empty arguments") {
        s.respondToReview("RV-1", "Thank you");
    }
    SECTION("respondToReview throws on empty review or message") {
        REQUIRE_THROWS_AS(s.respondToReview("", "msg"), InvalidReviewException);
        REQUIRE_THROWS_AS(s.respondToReview("RV-1", ""), InvalidReviewException);
    }
}

// ---------------------------------------------------------------------------
// Admin
// ---------------------------------------------------------------------------
TEST_CASE("Admin behaviours", "[users][admin]") {
    Admin a;
    a.setId("A-1");
    a.setFirstName("Admin");
    a.setLastName("Root");

    SECTION("banUser increments banned count") {
        a.banUser("U-1");
        REQUIRE(a.getBannedUsersCount() == 1);
    }
    SECTION("banUser throws on empty id") {
        REQUIRE_THROWS_AS(a.banUser(""), UserNotFoundException);
    }
    SECTION("approveProduct succeeds on valid product") {
        a.approveProduct(makeProduct());
    }
    SECTION("approveProduct throws on null") {
        REQUIRE_THROWS_AS(a.approveProduct(nullptr), ProductNotFoundException);
    }
    SECTION("approveProduct throws on invalid product") {
        auto* p = makeProduct();
        p->setId(""); // invalid
        REQUIRE_THROWS_AS(a.approveProduct(p), ECommerceException);
        delete p;
    }
    SECTION("resolveTicket closes the ticket") {
        Ticket t;
        t.setStatus("open");
        a.resolveTicket(&t);
        REQUIRE(t.getStatus() == "closed");
    }
    SECTION("resolveTicket throws on null") {
        REQUIRE_THROWS_AS(a.resolveTicket(nullptr), ECommerceException);
    }
    SECTION("viewReports returns string mentioning banned count") {
        a.banUser("U-1");
        REQUIRE(a.viewReports().find("banned=1") != std::string::npos);
    }
    SECTION("manageRoles appends permission") {
        a.manageRoles("U-1", "admin");
        REQUIRE(a.getPermissions().size() == 1);
    }
    SECTION("manageRoles throws on empty args") {
        REQUIRE_THROWS_AS(a.manageRoles("", "admin"), UserNotFoundException);
        REQUIRE_THROWS_AS(a.manageRoles("U-1", ""), UserNotFoundException);
    }
}

// ---------------------------------------------------------------------------
// Manager
// ---------------------------------------------------------------------------
TEST_CASE("Manager behaviours", "[users][manager]") {
    Manager m;
    m.setId("M-1");
    m.setDepartment("Sales");

    SECTION("assignTask increments counter") {
        m.assignTask("U-1", "close deals");
        REQUIRE(m.getTasksAssigned() == 1);
    }
    SECTION("assignTask throws on empty args") {
        REQUIRE_THROWS_AS(m.assignTask("", "task"), UserNotFoundException);
        REQUIRE_THROWS_AS(m.assignTask("U-1", ""), UserNotFoundException);
    }
    SECTION("reviewPerformance returns string mentioning user") {
        REQUIRE(m.reviewPerformance("U-1").find("U-1") != std::string::npos);
    }
    SECTION("reviewPerformance throws on empty user") {
        REQUIRE_THROWS_AS(m.reviewPerformance(""), UserNotFoundException);
    }
    SECTION("approveRefund approves submitted request") {
        ReturnRequest req;
        req.setStatus("submitted");
        m.approveRefund(&req);
        REQUIRE(req.getStatus() == "approved");
    }
    SECTION("approveRefund throws on null") {
        REQUIRE_THROWS_AS(m.approveRefund(nullptr), ECommerceException);
    }
    SECTION("approveRefund throws when not submitted") {
        ReturnRequest req;
        req.setStatus("pending");
        REQUIRE_THROWS_AS(m.approveRefund(&req), ECommerceException);
    }
    SECTION("generateReport mentions department and counters") {
        m.assignTask("U-1", "task");
        std::string s = m.generateReport();
        REQUIRE(s.find("Sales") != std::string::npos);
        REQUIRE(s.find("tasks=1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// WarehouseStaff
// ---------------------------------------------------------------------------
TEST_CASE("WarehouseStaff behaviours", "[users][warehousestaff]") {
    WarehouseStaff w;
    w.setId("W-1");
    w.setWarehouseId("WH-1");

    SECTION("pickOrder increments processed count") {
        Order o;
        w.pickOrder(&o);
        REQUIRE(w.getItemsProcessed() == 1);
    }
    SECTION("pickOrder throws on null") {
        REQUIRE_THROWS_AS(w.pickOrder(nullptr), ECommerceException);
    }
    SECTION("packOrder increments processed count") {
        Order o;
        w.packOrder(&o);
        REQUIRE(w.getItemsProcessed() == 1);
    }
    SECTION("packOrder throws on null") {
        REQUIRE_THROWS_AS(w.packOrder(nullptr), ECommerceException);
    }
    SECTION("markShipped ships a confirmed order") {
        Order o;
        o.setStatus("confirmed");
        w.markShipped(&o);
        REQUIRE(o.getStatus() == "shipped");
    }
    SECTION("markShipped throws on null") {
        REQUIRE_THROWS_AS(w.markShipped(nullptr), ECommerceException);
    }
    SECTION("markShipped throws when order not confirmed") {
        Order o;
        o.setStatus("pending");
        REQUIRE_THROWS_AS(w.markShipped(&o), ECommerceException);
    }
    SECTION("restockItem increments processed count") {
        w.restockItem("P1", 5);
        REQUIRE(w.getItemsProcessed() == 5);
    }
    SECTION("restockItem throws on empty product id") {
        REQUIRE_THROWS_AS(w.restockItem("", 5), ProductNotFoundException);
    }
    SECTION("restockItem throws on non-positive qty") {
        REQUIRE_THROWS_AS(w.restockItem("P1", 0), ECommerceException);
        REQUIRE_THROWS_AS(w.restockItem("P1", -1), ECommerceException);
    }
}

// ---------------------------------------------------------------------------
// DeliveryAgent
// ---------------------------------------------------------------------------
TEST_CASE("DeliveryAgent behaviours", "[users][deliveryagent]") {
    DeliveryAgent d;
    d.setId("D-1");
    d.setVehicleId("V-1");

    SECTION("pickupShipment appends to assigned list") {
        Shipment s;
        d.pickupShipment(&s);
        REQUIRE(d.getAssignedShipments().size() == 1);
    }
    SECTION("pickupShipment throws on null") {
        REQUIRE_THROWS_AS(d.pickupShipment(nullptr), ECommerceException);
    }
    SECTION("deliver ships in-transit shipment") {
        Shipment s;
        s.setStatus("shipped");
        d.deliver(&s);
        REQUIRE(s.getStatus() == "delivered");
    }
    SECTION("deliver throws on null") {
        REQUIRE_THROWS_AS(d.deliver(nullptr), ECommerceException);
    }
    SECTION("deliver throws when shipment not in transit") {
        Shipment s;
        s.setStatus("created");
        REQUIRE_THROWS_AS(d.deliver(&s), ECommerceException);
    }
    SECTION("markFailed updates shipment status with reason") {
        Shipment s;
        d.markFailed(&s, "no answer");
        REQUIRE(s.getStatus().find("failed:no answer") != std::string::npos);
    }
    SECTION("markFailed throws on null") {
        REQUIRE_THROWS_AS(d.markFailed(nullptr, "x"), ECommerceException);
    }
    SECTION("updateLocation accepts valid GPS") {
        GPSPosition loc(53.9, 27.56, 5.0, 0);
        d.updateLocation(loc);
        REQUIRE(d.getCurrentLocation().getLatitude() == 53.9);
    }
    SECTION("updateLocation throws on invalid GPS") {
        GPSPosition bad(200.0, 0, 0, 0);
        REQUIRE_THROWS_AS(d.updateLocation(bad), ECommerceException);
    }
}

// ---------------------------------------------------------------------------
// CustomerServiceAgent
// ---------------------------------------------------------------------------
TEST_CASE("CustomerServiceAgent behaviours", "[users][support]") {
    CustomerServiceAgent a;
    a.setId("CS-1");

    Customer c;
    c.setId("C-1");

    SECTION("openTicket creates and stores ticket") {
        Ticket* t = a.openTicket(&c, "Order delayed");
        REQUIRE(t != nullptr);
        REQUIRE(t->getStatus() == "open");
        REQUIRE(a.getActiveTickets().size() == 1);
        REQUIRE(a.getTicketsHandled() == 1);
    }
    SECTION("openTicket throws on null customer") {
        REQUIRE_THROWS_AS(a.openTicket(nullptr, "subject"), UserNotFoundException);
    }
    SECTION("openTicket throws on empty subject") {
        REQUIRE_THROWS_AS(a.openTicket(&c, ""), ECommerceException);
    }
    SECTION("closeTicket closes an open ticket") {
        Ticket* t = a.openTicket(&c, "subject");
        a.closeTicket(t);
        REQUIRE(t->getStatus() == "closed");
    }
    SECTION("closeTicket throws on null") {
        REQUIRE_THROWS_AS(a.closeTicket(nullptr), ECommerceException);
    }
    SECTION("escalateTicket escalates an open ticket") {
        Ticket* t = a.openTicket(&c, "subject");
        a.escalateTicket(t);
        REQUIRE(t->getStatus() == "escalated");
        REQUIRE(t->getPriority() == "high");
    }
    SECTION("escalateTicket throws on null") {
        REQUIRE_THROWS_AS(a.escalateTicket(nullptr), ECommerceException);
    }
    SECTION("respondToCustomer adds message to ticket") {
        Ticket* t = a.openTicket(&c, "subject");
        a.respondToCustomer(t, "Sorry for delay");
        REQUIRE(t->getMessages().size() == 1);
    }
    SECTION("respondToCustomer throws on null") {
        REQUIRE_THROWS_AS(a.respondToCustomer(nullptr, "msg"), ECommerceException);
    }
    SECTION("respondToCustomer throws on empty message") {
        Ticket* t = a.openTicket(&c, "subject");
        REQUIRE_THROWS_AS(a.respondToCustomer(t, ""), ECommerceException);
    }
}
