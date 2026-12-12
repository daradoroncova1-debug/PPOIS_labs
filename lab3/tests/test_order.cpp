// Модульные тесты для Cart, CartItem, Order, OrderItem, Invoice, Receipt, ReturnRequest.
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

static PhysicalProduct* makeProduct(const std::string& id = "P1", long long stock = 10) {
    auto* p = new PhysicalProduct();
    p->setId(id);
    p->setName("Keyboard");
    p->setPrice(Money(5000, "USD", 2));
    p->setInStock(stock);
    p->setWeightGrams(800);
    return p;
}

static PercentageDiscount* makePctDiscount(int percent) {
    auto* d = new PercentageDiscount();
    d->setCode("SAVE10");
    d->setPercent(percent);
    d->setValidUntil(0); // always valid
    return d;
}

// ---------------------------------------------------------------------------
// CartItem
// ---------------------------------------------------------------------------
TEST_CASE("CartItem behaviours", "[order][cartitem]") {
    CartItem ci;
    ci.setProduct(makeProduct());
    ci.setQuantity(2);
    ci.setUnitPriceMinor(5000);
    SECTION("calculateSubtotal multiplies price by quantity") {
        REQUIRE(ci.calculateSubtotal() == 10000);
    }
    SECTION("calculateSubtotal adds gift wrap fee when enabled") {
        ci.setGiftWrap(true);
        REQUIRE(ci.calculateSubtotal() == 10500);
    }
    SECTION("calculateSubtotal throws on null product") {
        CartItem bad;
        bad.setQuantity(2);
        bad.setUnitPriceMinor(100);
        REQUIRE_THROWS_AS(bad.calculateSubtotal(), ProductNotFoundException);
    }
    SECTION("increaseQuantity accumulates") {
        ci.increaseQuantity(3);
        REQUIRE(ci.getQuantity() == 5);
    }
    SECTION("increaseQuantity throws on non-positive delta") {
        REQUIRE_THROWS_AS(ci.increaseQuantity(0), ECommerceException);
        REQUIRE_THROWS_AS(ci.increaseQuantity(-1), ECommerceException);
    }
    SECTION("decreaseQuantity reduces") {
        ci.decreaseQuantity(1);
        REQUIRE(ci.getQuantity() == 1);
    }
    SECTION("decreaseQuantity throws on non-positive delta") {
        REQUIRE_THROWS_AS(ci.decreaseQuantity(0), ECommerceException);
    }
    SECTION("decreaseQuantity throws when delta exceeds quantity") {
        REQUIRE_THROWS_AS(ci.decreaseQuantity(10), ECommerceException);
    }
    SECTION("describe mentions product name and quantity") {
        std::string s = ci.describe();
        REQUIRE(s.find("Keyboard") != std::string::npos);
        REQUIRE(s.find("x2") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Cart
// ---------------------------------------------------------------------------
TEST_CASE("Cart behaviours", "[order][cart]") {
    Cart cart;
    cart.setCurrency("USD");
    SECTION("addItem appends and updates subtotal") {
        cart.addItem(makeProduct(), 2);
        REQUIRE(cart.getItems().size() == 1);
        REQUIRE(cart.getSubtotalMinor() == 10000);
    }
    SECTION("addItem throws on null product") {
        REQUIRE_THROWS_AS(cart.addItem(nullptr, 1), ProductNotFoundException);
    }
    SECTION("addItem throws on non-positive qty") {
        REQUIRE_THROWS_AS(cart.addItem(makeProduct(), 0), ECommerceException);
    }
    SECTION("addItem throws when qty exceeds stock") {
        REQUIRE_THROWS_AS(cart.addItem(makeProduct("P1", 5), 10), OutOfStockException);
    }
    SECTION("removeItem drops item and updates subtotal") {
        cart.addItem(makeProduct(), 2);
        cart.removeItem("P1");
        REQUIRE(cart.getItems().empty());
        REQUIRE(cart.getSubtotalMinor() == 0);
    }
    SECTION("removeItem throws when product not in cart") {
        REQUIRE_THROWS_AS(cart.removeItem("missing"), ProductNotFoundException);
    }
    SECTION("clear empties cart and resets counters") {
        cart.addItem(makeProduct(), 2);
        cart.clear();
        REQUIRE(cart.getItems().empty());
        REQUIRE(cart.getSubtotalMinor() == 0);
    }
    SECTION("calculateTotal throws on empty cart") {
        REQUIRE_THROWS_AS(cart.calculateTotal(), CartEmptyException);
    }
    SECTION("calculateTotal returns subtotal minus discount") {
        cart.addItem(makeProduct(), 2);
        REQUIRE(cart.calculateTotal() == 10000);
    }
    SECTION("applyCoupon with valid coupon sets discount") {
        cart.addItem(makeProduct(), 2);
        auto* c = new Coupon();
        c->setCode("SAVE10");
        c->setActive(true);
        c->setUsageLimit(5);
        c->setUsedCount(0);
        c->setExpiresAt(0);
        c->setDiscount(makePctDiscount(10));
        REQUIRE(cart.applyCoupon(c));
        REQUIRE(cart.getCouponCode() == "SAVE10");
        REQUIRE(cart.getDiscountAppliedMinor() == 1000);
    }
    SECTION("applyCoupon throws on null coupon") {
        REQUIRE_THROWS_AS(cart.applyCoupon(nullptr), InvalidCouponException);
    }
    SECTION("applyCoupon throws on invalid coupon") {
        auto* c = new Coupon();
        c->setActive(false); // invalid
        REQUIRE_THROWS_AS(cart.applyCoupon(c), InvalidCouponException);
    }
    SECTION("checkout throws on empty cart") {
        REQUIRE_THROWS_AS(cart.checkout(), CartEmptyException);
    }
    SECTION("checkout returns a confirmed Order with id") {
        cart.addItem(makeProduct(), 2);
        Order* o = cart.checkout();
        REQUIRE(o != nullptr);
        REQUIRE_FALSE(o->getId().empty());
        REQUIRE(o->getStatus() == "confirmed");
        REQUIRE(o->getTotalAmount().getAmountMinor() == 10000);
    }
}

// ---------------------------------------------------------------------------
// OrderItem
// ---------------------------------------------------------------------------
TEST_CASE("OrderItem behaviours", "[order][orderitem]") {
    OrderItem oi;
    oi.setProduct(makeProduct());
    oi.setQuantity(3);
    oi.setUnitPriceMinor(5000);
    SECTION("calculateTotal computes line total") {
        oi.calculateTotal();
        REQUIRE(oi.getLineTotalMinor() == 15000);
    }
    SECTION("calculateTotal adds gift wrap fee when enabled") {
        oi.setGiftWrap(true);
        oi.calculateTotal();
        REQUIRE(oi.getLineTotalMinor() == 15500);
    }
    SECTION("calculateTotal throws on null product") {
        OrderItem bad;
        bad.setQuantity(2);
        bad.setUnitPriceMinor(100);
        REQUIRE_THROWS_AS(bad.calculateTotal(), ProductNotFoundException);
    }
    SECTION("describe mentions product name and line total") {
        oi.calculateTotal();
        std::string s = oi.describe();
        REQUIRE(s.find("Keyboard") != std::string::npos);
        REQUIRE(s.find("15000") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Order
// ---------------------------------------------------------------------------
TEST_CASE("Order state transitions", "[order][order]") {
    Order o;
    o.setId("ORD-1");
    o.setShippingAddress(makeAddr("220001"));
    o.setStatus("created");

    SECTION("confirm happy path sets status to confirmed") {
        o.confirm();
        REQUIRE(o.getStatus() == "confirmed");
        REQUIRE(o.getPlacedAt() > 0);
    }
    SECTION("confirm throws when status not allowed") {
        o.setStatus("shipped");
        REQUIRE_THROWS_AS(o.confirm(), ECommerceException);
    }
    SECTION("confirm throws when shipping address invalid") {
        o.setShippingAddress(Address());
        REQUIRE_THROWS_AS(o.confirm(), InvalidAddressException);
    }
    SECTION("cancel happy path sets status to cancelled") {
        o.cancel();
        REQUIRE(o.getStatus() == "cancelled");
    }
    SECTION("cancel throws when order shipped") {
        o.setStatus("shipped");
        REQUIRE_THROWS_AS(o.cancel(), ECommerceException);
    }
    SECTION("cancel throws when order delivered") {
        o.setStatus("delivered");
        REQUIRE_THROWS_AS(o.cancel(), ECommerceException);
    }
    SECTION("ship requires confirmed status") {
        o.setStatus("confirmed");
        o.ship(nullptr);
        REQUIRE(o.getStatus() == "shipped");
        REQUIRE(o.getShippedAt() > 0);
    }
    SECTION("ship throws when not confirmed") {
        o.setStatus("pending");
        REQUIRE_THROWS_AS(o.ship(nullptr), ECommerceException);
    }
    SECTION("deliver requires shipped status") {
        o.setStatus("shipped");
        o.deliver();
        REQUIRE(o.getStatus() == "delivered");
        REQUIRE(o.getDeliveredAt() > 0);
    }
    SECTION("deliver throws when not shipped") {
        o.setStatus("confirmed");
        REQUIRE_THROWS_AS(o.deliver(), ECommerceException);
    }
    SECTION("requestReturn returns submitted request after delivery") {
        o.setStatus("shipped");
        o.deliver();
        std::vector<OrderItem*> items = { new OrderItem() };
        ReturnRequest* r = o.requestReturn(items);
        REQUIRE(r != nullptr);
        REQUIRE(r->getStatus() == "submitted");
        REQUIRE(r->getOrder() == &o);
    }
    SECTION("requestReturn throws on empty items") {
        o.setStatus("delivered");
        REQUIRE_THROWS_AS(o.requestReturn({}), ECommerceException);
    }
    SECTION("requestReturn throws when not delivered") {
        o.setStatus("shipped");
        OrderItem* oi = new OrderItem();
        REQUIRE_THROWS_AS(o.requestReturn({oi}), ECommerceException);
    }
    SECTION("track returns id and status") {
        o.setStatus("confirmed");
        std::string s = o.track();
        REQUIRE(s.find("ORD-1") != std::string::npos);
        REQUIRE(s.find("confirmed") != std::string::npos);
    }
    SECTION("describe mentions id, status and total") {
        o.setTotalAmount(Money(5000, "USD", 2));
        o.setStatus("confirmed");
        std::string s = o.describe();
        REQUIRE(s.find("ORD-1") != std::string::npos);
        REQUIRE(s.find("confirmed") != std::string::npos);
        REQUIRE(s.find("USD") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Invoice
// ---------------------------------------------------------------------------
TEST_CASE("Invoice behaviours", "[order][invoice]") {
    Invoice inv;
    Customer c;
    c.setId("C-1");
    inv.setCustomer(&c);
    inv.setTotalMinor(10000);

    SECTION("generate assigns number and tax") {
        inv.generate();
        REQUIRE_FALSE(inv.getNumber().empty());
        REQUIRE(inv.getTaxAmountMinor() == 2000); // 20% of 10000
        REQUIRE(inv.getIssueDate() > 0);
    }
    SECTION("generate throws on null customer") {
        Invoice bad;
        bad.setTotalMinor(100);
        REQUIRE_THROWS_AS(bad.generate(), ECommerceException);
    }
    SECTION("calculateTax returns 20 percent of total") {
        REQUIRE(inv.calculateTax() == 2000);
    }
    SECTION("sendToCustomer works after generate") {
        inv.generate();
        inv.sendToCustomer();
    }
    SECTION("sendToCustomer throws before generate") {
        Invoice fresh;
        fresh.setCustomer(&c);
        REQUIRE_THROWS_AS(fresh.sendToCustomer(), ECommerceException);
    }
    SECTION("sendToCustomer throws on null customer") {
        inv.generate();
        Invoice bad;
        bad.setNumber("INV-1");
        REQUIRE_THROWS_AS(bad.sendToCustomer(), ECommerceException);
    }
    SECTION("markPaid changes state to paid") {
        inv.markPaid();
        REQUIRE(inv.getPaid());
    }
    SECTION("markPaid throws when already paid") {
        inv.markPaid();
        REQUIRE_THROWS_AS(inv.markPaid(), ECommerceException);
    }
    SECTION("describe mentions number and paid/due state") {
        inv.setNumber("INV-1");
        std::string s = inv.describe();
        REQUIRE(s.find("INV-1") != std::string::npos);
        REQUIRE(s.find("due") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Receipt
// ---------------------------------------------------------------------------
TEST_CASE("Receipt behaviours", "[order][receipt]") {
    Receipt r;
    Order o;
    o.setId("ORD-1");
    r.setOrder(&o);
    r.setAmount(Money(5000, "USD", 2));
    r.setPaymentMethod("CreditCard");

    SECTION("generate assigns id and timestamp") {
        r.generate();
        REQUIRE_FALSE(r.getId().empty());
        REQUIRE(r.getTimestamp() > 0);
    }
    SECTION("generate throws on null order") {
        Receipt bad;
        REQUIRE_THROWS_AS(bad.generate(), ECommerceException);
    }
    SECTION("format mentions id, amount and method") {
        r.setId("RCP-1");
        std::string s = r.format();
        REQUIRE(s.find("RCP-1") != std::string::npos);
        REQUIRE(s.find("USD") != std::string::npos);
        REQUIRE(s.find("CreditCard") != std::string::npos);
    }
    SECTION("sendByEmail returns true after generation") {
        r.generate();
        REQUIRE(r.sendByEmail("user@example.com"));
    }
    SECTION("sendByEmail throws on empty email") {
        REQUIRE_THROWS_AS(r.sendByEmail(""), ECommerceException);
    }
    SECTION("sendByEmail throws before generation") {
        Receipt fresh;
        REQUIRE_THROWS_AS(fresh.sendByEmail("user@example.com"), ECommerceException);
    }
}

// ---------------------------------------------------------------------------
// ReturnRequest
// ---------------------------------------------------------------------------
TEST_CASE("ReturnRequest state transitions", "[order][return]") {
    ReturnRequest r;
    Order o;
    o.setId("ORD-1");
    r.setOrder(&o);

    SECTION("submit sets id and status to submitted") {
        r.submit();
        REQUIRE_FALSE(r.getId().empty());
        REQUIRE(r.getStatus() == "submitted");
        REQUIRE(r.getRequestedAt() > 0);
    }
    SECTION("submit throws on null order") {
        ReturnRequest bad;
        REQUIRE_THROWS_AS(bad.submit(), ECommerceException);
    }
    SECTION("approve transitions submitted to approved") {
        Manager m;
        m.setId("M-1");
        r.submit();
        r.approve(&m);
        REQUIRE(r.getStatus() == "approved");
    }
    SECTION("approve throws on null manager") {
        r.submit();
        REQUIRE_THROWS_AS(r.approve(nullptr), ECommerceException);
    }
    SECTION("approve throws when not submitted") {
        Manager m;
        m.setId("M-1");
        REQUIRE_THROWS_AS(r.approve(&m), ECommerceException);
    }
    SECTION("reject transitions submitted to rejected with reason") {
        r.submit();
        r.reject("damaged");
        REQUIRE(r.getStatus().find("rejected:damaged") != std::string::npos);
    }
    SECTION("reject throws when not submitted") {
        REQUIRE_THROWS_AS(r.reject("x"), ECommerceException);
    }
    SECTION("processRefund returns sum and marks status refunded") {
        Manager m;
        m.setId("M-1");
        r.submit();
        r.approve(&m);
        OrderItem* oi = new OrderItem();
        oi->setProduct(makeProduct());
        oi->setQuantity(2);
        oi->setUnitPriceMinor(5000);
        r.setItems({oi});
        long long refund = r.processRefund();
        REQUIRE(refund == 10000);
        REQUIRE(r.getStatus() == "refunded");
    }
    SECTION("processRefund throws when not approved") {
        r.submit();
        REQUIRE_THROWS_AS(r.processRefund(), ECommerceException);
    }
    SECTION("describe mentions id, status and item count") {
        r.setId("RET-1");
        r.setStatus("submitted");
        r.setItems({new OrderItem(), new OrderItem()});
        std::string s = r.describe();
        REQUIRE(s.find("RET-1") != std::string::npos);
        REQUIRE(s.find("submitted") != std::string::npos);
        REQUIRE(s.find("items=2") != std::string::npos);
    }
}
