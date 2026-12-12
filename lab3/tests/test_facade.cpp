// Модульные тесты для фасада ECommerceStore (сквозные сценарии).
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Address makeAddr() {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode("220001", "BY", "NNNNNN"),
                   GPSPosition(53.9, 27.56, 5.0, 0));
}

static Customer* makeCustomer() {
    auto* c = new Customer();
    c->setId("C-1");
    c->setFirstName("Ivan");
    c->setLastName("Petrov");
    c->setEmail("c@example.com");
    c->setAddress(makeAddr());
    c->setActive(true);
    return c;
}

static Seller* makeSeller() {
    auto* s = new Seller();
    s->setId("S-1");
    s->setStoreName("Best Store");
    s->setFirstName("Anna");
    s->setLastName("Seller");
    s->setEmail("s@example.com");
    return s;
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

static Wallet* makeWallet(long long balance = 1000000) {
    auto* w = new Wallet();
    w->setId("W-1");
    w->setCurrency("USD");
    w->setBalanceMinor(balance);
    w->setType("Wallet");
    return w;
}

// ---------------------------------------------------------------------------
// ECommerceStore facade
// ---------------------------------------------------------------------------
TEST_CASE("ECommerceStore end-to-end", "[facade]") {
    SECTION("registerCustomer adds to list") {
        ECommerceStore store("MyStore", "USD");
        store.registerCustomer(makeCustomer());
        REQUIRE(store.getCustomers().size() == 1);
    }
    SECTION("registerCustomer throws on null") {
        ECommerceStore store("MyStore", "USD");
        REQUIRE_THROWS_AS(store.registerCustomer(nullptr), UserNotFoundException);
    }
    SECTION("addProduct adds to list under a seller") {
        ECommerceStore store("MyStore", "USD");
        auto* s = makeSeller();
        store.addProduct(makeProduct(), s);
        REQUIRE(store.getProducts().size() == 1);
        REQUIRE(store.getProducts()[0]->getSeller() == s);
    }
    SECTION("addProduct throws on null product") {
        ECommerceStore store("MyStore", "USD");
        auto* s = makeSeller();
        REQUIRE_THROWS_AS(store.addProduct(nullptr, s), ProductNotFoundException);
    }
    SECTION("addProduct throws on null seller") {
        ECommerceStore store("MyStore", "USD");
        REQUIRE_THROWS_AS(store.addProduct(makeProduct(), nullptr), UserNotFoundException);
    }
    SECTION("placeOrder end-to-end returns Order with non-empty id") {
        ECommerceStore store("MyStore", "USD");
        auto* c = makeCustomer();
        auto* s = makeSeller();
        store.registerCustomer(c);
        store.addProduct(makeProduct(), s);
        auto* cart = new Cart();
        cart->setCurrency("USD");
        cart->addItem(store.getProducts()[0], 2);
        Order* o = store.placeOrder(c, cart);
        REQUIRE(o != nullptr);
        REQUIRE_FALSE(o->getId().empty());
        REQUIRE(store.getOrders().size() == 1);
    }
    SECTION("placeOrder throws on null customer") {
        ECommerceStore store("MyStore", "USD");
        auto* cart = new Cart();
        cart->setCurrency("USD");
        REQUIRE_THROWS_AS(store.placeOrder(nullptr, cart), UserNotFoundException);
    }
    SECTION("placeOrder throws on null cart") {
        ECommerceStore store("MyStore", "USD");
        auto* c = makeCustomer();
        REQUIRE_THROWS_AS(store.placeOrder(c, nullptr), CartEmptyException);
    }
    SECTION("processPayment end-to-end creates a processed Payment") {
        ECommerceStore store("MyStore", "USD");
        auto* o = new Order();
        o->setId("ORD-1");
        o->setTotalAmount(Money(5000, "USD", 2));
        Payment* p = store.processPayment(o, makeWallet());
        REQUIRE(p != nullptr);
        REQUIRE(p->isSuccess());
        REQUIRE(p->getStatus() == "processed");
        REQUIRE_FALSE(p->getTransactionId().empty());
        REQUIRE(p->getMethod() == "Wallet");
    }
    SECTION("processPayment throws on null order") {
        ECommerceStore store("MyStore", "USD");
        REQUIRE_THROWS_AS(store.processPayment(nullptr, makeWallet()), OrderNotFoundException);
    }
    SECTION("processPayment throws on null payment method") {
        ECommerceStore store("MyStore", "USD");
        auto* o = new Order();
        o->setId("ORD-1");
        o->setTotalAmount(Money(5000, "USD", 2));
        REQUIRE_THROWS_AS(store.processPayment(o, nullptr), InvalidPaymentException);
    }
    SECTION("processPayment throws when payment method invalid") {
        ECommerceStore store("MyStore", "USD");
        auto* o = new Order();
        o->setId("ORD-1");
        o->setTotalAmount(Money(5000, "USD", 2));
        Wallet* w = new Wallet(); // no currency set → validate returns false
        REQUIRE_THROWS_AS(store.processPayment(o, w), PaymentDeclinedException);
    }
    SECTION("manageReturns approves and refunds a submitted request") {
        ECommerceStore store("MyStore", "USD");
        auto* o = new Order();
        o->setId("ORD-1");
        auto* req = new ReturnRequest();
        req->setOrder(o);
        req->submit(); // status becomes "submitted"
        OrderItem* oi = new OrderItem();
        oi->setProduct(makeProduct());
        oi->setQuantity(2);
        oi->setUnitPriceMinor(5000);
        req->setItems({oi});
        Manager m;
        m.setId("M-1");
        store.manageReturns(req, &m);
        REQUIRE(req->getStatus() == "refunded");
        REQUIRE(req->getOrder() == o);
    }
    SECTION("manageReturns throws on null request") {
        ECommerceStore store("MyStore", "USD");
        Manager m;
        m.setId("M-1");
        REQUIRE_THROWS_AS(store.manageReturns(nullptr, &m), ECommerceException);
    }
    SECTION("manageReturns throws on null manager") {
        ECommerceStore store("MyStore", "USD");
        auto* o = new Order();
        auto* req = new ReturnRequest();
        req->setOrder(o);
        req->submit();
        REQUIRE_THROWS_AS(store.manageReturns(req, nullptr), UserNotFoundException);
    }
    SECTION("generateReport mentions store name") {
        ECommerceStore store("MyStore", "USD");
        store.registerCustomer(makeCustomer());
        std::string r = store.generateReport();
        REQUIRE(r.find("MyStore") != std::string::npos);
        REQUIRE(r.find("customers=1") != std::string::npos);
    }
    SECTION("listProducts returns the registered products") {
        ECommerceStore store("MyStore", "USD");
        auto* s = makeSeller();
        store.addProduct(makeProduct("P1"), s);
        store.addProduct(makeProduct("P2"), s);
        std::vector<Product*> v = store.listProducts();
        REQUIRE(v.size() == 2);
    }
    SECTION("listProducts is empty before adding anything") {
        ECommerceStore store("MyStore", "USD");
        REQUIRE(store.listProducts().empty());
    }
}
