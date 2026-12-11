// Модульные тесты для Discount, PercentageDiscount, FixedDiscount, Coupon, PromoCode, Wishlist, LoyaltyProgram, RewardPoint, NotificationService, EmailCampaign.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;
using Catch::Approx;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Address makeAddr() {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode("220001", "BY", "NNNNNN"),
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

static Customer* makeCustomer() {
    auto* c = new Customer();
    c->setId("C-1");
    c->setFirstName("Ivan");
    c->setLastName("Petrov");
    c->setAddress(makeAddr());
    return c;
}

static Coupon* makeValidCoupon(const std::string& code, int usageLimit, Discount* d) {
    auto* c = new Coupon();
    c->setCode(code);
    c->setActive(true);
    c->setUsageLimit(usageLimit);
    c->setUsedCount(0);
    c->setExpiresAt(0);
    c->setDiscount(d);
    return c;
}

// ---------------------------------------------------------------------------
// PercentageDiscount
// ---------------------------------------------------------------------------
TEST_CASE("PercentageDiscount behaviours", "[marketing][percentage]") {
    PercentageDiscount d;
    d.setCode("SAVE10");
    d.setPercent(10);
    d.setValidUntil(0);
    SECTION("apply reduces amount by percent") {
        REQUIRE(d.apply(10000) == 9000);
    }
    SECTION("apply with 0 percent returns original amount") {
        d.setPercent(0);
        REQUIRE(d.apply(10000) == 10000);
    }
    SECTION("apply with 100 percent returns zero") {
        d.setPercent(100);
        REQUIRE(d.apply(10000) == 0);
    }
    SECTION("apply respects maxAmount cap") {
        d.setMaxAmountMinor(500);
        REQUIRE(d.apply(10000) == 9500); // disc capped at 500
    }
    SECTION("apply throws on bad percent") {
        d.setPercent(-1);
        REQUIRE_THROWS_AS(d.apply(10000), InvalidCouponException);
        d.setPercent(101);
        REQUIRE_THROWS_AS(d.apply(10000), InvalidCouponException);
    }
    SECTION("describe mentions percentage") {
        REQUIRE(d.describe().find("PercentageDiscount") != std::string::npos);
        REQUIRE(d.describe().find("10%") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// FixedDiscount
// ---------------------------------------------------------------------------
TEST_CASE("FixedDiscount behaviours", "[marketing][fixed]") {
    FixedDiscount d;
    d.setCode("SAVE5");
    d.setAmountMinor(500);
    d.setMinOrderMinor(1000);
    d.setValidUntil(0);
    SECTION("apply subtracts fixed amount when above minimum") {
        REQUIRE(d.apply(5000) == 4500);
    }
    SECTION("apply throws when order below minimum") {
        REQUIRE_THROWS_AS(d.apply(500), InvalidCouponException);
    }
    SECTION("apply returns 0 when discount exceeds amount") {
        d.setAmountMinor(10000);
        REQUIRE(d.apply(5000) == 0);
    }
    SECTION("describe mentions fixed amount") {
        REQUIRE(d.describe().find("FixedDiscount") != std::string::npos);
        REQUIRE(d.describe().find("500") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Coupon
// ---------------------------------------------------------------------------
TEST_CASE("Coupon behaviours", "[marketing][coupon]") {
    PercentageDiscount* disc = new PercentageDiscount();
    disc->setPercent(10);
    disc->setValidUntil(0);
    SECTION("redeem increments used count when valid") {
        auto* c = makeValidCoupon("SAVE10", 5, disc);
        c->redeem();
        REQUIRE(c->getUsedCount() == 1);
        delete c;
    }
    SECTION("redeem throws when usage limit reached") {
        auto* c = makeValidCoupon("SAVE10", 1, disc);
        c->redeem();
        REQUIRE_THROWS_AS(c->redeem(), InvalidCouponException);
        delete c;
    }
    SECTION("isValid false when inactive") {
        auto* c = makeValidCoupon("SAVE10", 5, disc);
        c->setActive(false);
        REQUIRE_FALSE(c->isValid());
        delete c;
    }
    SECTION("isValid false when expired") {
        auto* c = makeValidCoupon("SAVE10", 5, disc);
        c->setExpiresAt(std::time(nullptr) - 100);
        REQUIRE_FALSE(c->isValid());
        delete c;
    }
    SECTION("isValid false when discount missing") {
        Coupon c;
        c.setActive(true);
        c.setUsageLimit(5);
        c.setUsedCount(0);
        c.setExpiresAt(0);
        REQUIRE_FALSE(c.isValid());
    }
    SECTION("redeem throws when coupon invalid") {
        Coupon c;
        c.setActive(false);
        REQUIRE_THROWS_AS(c.redeem(), InvalidCouponException);
    }
    SECTION("describe mentions code and usage") {
        auto* c = makeValidCoupon("SAVE10", 5, disc);
        std::string s = c->describe();
        REQUIRE(s.find("SAVE10") != std::string::npos);
        REQUIRE(s.find("0/5") != std::string::npos);
        delete c;
    }
}

// ---------------------------------------------------------------------------
// PromoCode
// ---------------------------------------------------------------------------
TEST_CASE("PromoCode behaviours", "[marketing][promocode]") {
    PromoCode p;
    p.setCode("WELCOME");
    p.setFirstOrderOnly(true);
    PercentageDiscount* d = new PercentageDiscount();
    d->setPercent(15);
    d->setValidUntil(0);
    p.setDiscount(d);

    SECTION("validate succeeds for first-order customer with empty history") {
        auto* c = makeCustomer();
        REQUIRE(p.validate(c));
        delete c;
    }
    SECTION("validate throws when first order only but customer has history") {
        auto* c = makeCustomer();
        Order* o = new Order();
        o->setId("ORD-1");
        c->getOrderHistory().push_back(o);
        REQUIRE_THROWS_AS(p.validate(c), InvalidCouponException);
        delete c;
    }
    SECTION("validate throws on null customer") {
        REQUIRE_THROWS_AS(p.validate(nullptr), InvalidCredentialsException);
    }
    SECTION("validate throws when discount missing") {
        PromoCode bad;
        bad.setCode("X");
        auto* c = makeCustomer();
        REQUIRE_THROWS_AS(bad.validate(c), InvalidCouponException);
        delete c;
    }
    SECTION("apply increments uses today") {
        Order* o = new Order();
        o->setId("ORD-1");
        REQUIRE(p.apply(o));
        REQUIRE(p.getUsesToday() == 1);
    }
    SECTION("apply throws on null order") {
        REQUIRE_THROWS_AS(p.apply(nullptr), ECommerceException);
    }
    SECTION("apply throws when discount missing") {
        PromoCode bad;
        bad.setCode("X");
        Order* o = new Order();
        REQUIRE_THROWS_AS(bad.apply(o), InvalidCouponException);
    }
    SECTION("describe mentions code and category count") {
        p.setApplicableCategories({"books", "electronics"});
        std::string s = p.describe();
        REQUIRE(s.find("WELCOME") != std::string::npos);
        REQUIRE(s.find("cats=2") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Wishlist
// ---------------------------------------------------------------------------
TEST_CASE("Wishlist behaviours", "[marketing][wishlist]") {
    Wishlist w;
    auto* c = makeCustomer();
    w.setCustomer(c);

    SECTION("addItem appends product") {
        w.addItem(makeProduct());
        REQUIRE(w.getItems().size() == 1);
    }
    SECTION("addItem throws on null") {
        REQUIRE_THROWS_AS(w.addItem(nullptr), ProductNotFoundException);
    }
    SECTION("removeItem drops product by id") {
        w.addItem(makeProduct());
        w.removeItem("P1");
        REQUIRE(w.getItems().empty());
    }
    SECTION("removeItem throws when not found") {
        REQUIRE_THROWS_AS(w.removeItem("missing"), ProductNotFoundException);
    }
    SECTION("moveToCart transfers product to cart") {
        auto* cart = new Cart();
        cart->setCurrency("USD");
        w.addItem(makeProduct());
        w.moveToCart("P1", cart);
        REQUIRE(w.getItems().empty());
        REQUIRE(cart->getItems().size() == 1);
    }
    SECTION("moveToCart throws on null cart") {
        w.addItem(makeProduct());
        REQUIRE_THROWS_AS(w.moveToCart("P1", nullptr), ECommerceException);
    }
    SECTION("moveToCart throws when product not in wishlist") {
        auto* cart = new Cart();
        cart->setCurrency("USD");
        REQUIRE_THROWS_AS(w.moveToCart("missing", cart), ProductNotFoundException);
    }
    SECTION("share marks wishlist shared and returns token") {
        std::string token = w.share();
        REQUIRE(w.getShared());
        REQUIRE(token.find("wishlist-C-1") != std::string::npos);
    }
    SECTION("describe mentions item count and shared flag") {
        w.addItem(makeProduct());
        w.setShared(true);
        std::string s = w.describe();
        REQUIRE(s.find("Wishlist") != std::string::npos);
        REQUIRE(s.find("shared") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// LoyaltyProgram
// ---------------------------------------------------------------------------
TEST_CASE("LoyaltyProgram behaviours", "[marketing][loyalty]") {
    LoyaltyProgram lp;
    lp.setCustomer(makeCustomer());
    SECTION("earnPoints accumulates amount / 100") {
        lp.earnPoints(500);
        REQUIRE(lp.getPoints() == 5);
        REQUIRE(lp.getTotalSpentMinor() == 500);
    }
    SECTION("earnPoints throws on negative amount") {
        REQUIRE_THROWS_AS(lp.earnPoints(-1), ECommerceException);
    }
    SECTION("redeemPoints decreases balance") {
        lp.earnPoints(1000);
        REQUIRE(lp.redeemPoints(5) == 5);
        REQUIRE(lp.getPoints() == 5);
    }
    SECTION("redeemPoints throws when insufficient") {
        lp.earnPoints(100);
        REQUIRE_THROWS_AS(lp.redeemPoints(5), InsufficientFundsException);
    }
    SECTION("redeemPoints throws on non-positive qty") {
        REQUIRE_THROWS_AS(lp.redeemPoints(0), ECommerceException);
        REQUIRE_THROWS_AS(lp.redeemPoints(-1), ECommerceException);
    }
    SECTION("checkTierUpgrade assigns tiers based on spend") {
        REQUIRE(lp.checkTierUpgrade() == "bronze");
        lp.earnPoints(150000); // totalSpent > 100000, < 500000 → silver
        REQUIRE(lp.checkTierUpgrade() == "silver");
    }
    SECTION("checkTierUpgrade reaches gold at mid spend") {
        lp.setTotalSpentMinor(600000);
        REQUIRE(lp.checkTierUpgrade() == "gold");
    }
    SECTION("checkTierUpgrade reaches platinum at high spend") {
        lp.setTotalSpentMinor(1500000);
        REQUIRE(lp.checkTierUpgrade() == "platinum");
    }
    SECTION("describe mentions tier and points") {
        lp.setTier("gold");
        lp.setPoints(100);
        std::string s = lp.describe();
        REQUIRE(s.find("Loyalty") != std::string::npos);
        REQUIRE(s.find("gold") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// RewardPoint
// ---------------------------------------------------------------------------
TEST_CASE("RewardPoint behaviours", "[marketing][rewardpoint]") {
    RewardPoint rp;
    rp.setAmount(500);
    rp.setEarnedAt(std::time(nullptr) - 1000);
    rp.setExpiresAt(std::time(nullptr) + 86400);
    rp.setSource("purchase");
    SECTION("isExpired false when expires in future") {
        REQUIRE_FALSE(rp.isExpired());
    }
    SECTION("isExpired true when expiry in past") {
        rp.setExpiresAt(std::time(nullptr) - 100);
        REQUIRE(rp.isExpired());
    }
    SECTION("isExpired false when no expiry set") {
        rp.setExpiresAt(0);
        REQUIRE_FALSE(rp.isExpired());
    }
    SECTION("redeem returns amount and marks redeemed") {
        REQUIRE(rp.redeem() == 500);
        REQUIRE(rp.getRedeemed());
    }
    SECTION("redeem throws when already redeemed") {
        rp.redeem();
        REQUIRE_THROWS_AS(rp.redeem(), ECommerceException);
    }
    SECTION("redeem throws when expired") {
        rp.setExpiresAt(std::time(nullptr) - 100);
        REQUIRE_THROWS_AS(rp.redeem(), ECommerceException);
    }
    SECTION("describe mentions amount and source") {
        std::string s = rp.describe();
        REQUIRE(s.find("500") != std::string::npos);
        REQUIRE(s.find("purchase") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// NotificationService
// ---------------------------------------------------------------------------
TEST_CASE("NotificationService behaviours", "[marketing][notification]") {
    NotificationService ns;
    SECTION("notify increments sent count on valid args") {
        ns.notify("U-1", "Order shipped");
        REQUIRE(ns.getSentCount() == 1);
    }
    SECTION("notify throws on empty user id") {
        REQUIRE_THROWS_AS(ns.notify("", "msg"), ECommerceException);
    }
    SECTION("notify throws on empty message") {
        REQUIRE_THROWS_AS(ns.notify("U-1", ""), ECommerceException);
    }
    SECTION("subscribe adds channel to subscribers") {
        ns.subscribe("promotions");
        REQUIRE(ns.getSubscribers().size() == 1);
    }
    SECTION("subscribe throws on empty channel") {
        REQUIRE_THROWS_AS(ns.subscribe(""), ECommerceException);
    }
    SECTION("unsubscribe removes existing subscriber") {
        ns.subscribe("promotions");
        ns.unsubscribe("promotions");
        REQUIRE(ns.getSubscribers().empty());
    }
    SECTION("unsubscribe throws when not subscribed") {
        REQUIRE_THROWS_AS(ns.unsubscribe("missing"), ECommerceException);
    }
    SECTION("logActivity returns counters string") {
        ns.notify("U-1", "msg");
        ns.subscribe("ch");
        std::string s = ns.logActivity();
        REQUIRE(s.find("sent=1") != std::string::npos);
        REQUIRE(s.find("subs=1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// EmailCampaign
// ---------------------------------------------------------------------------
TEST_CASE("EmailCampaign behaviours", "[marketing][email]") {
    EmailCampaign ec;
    ec.setCampaignId("CAMP-1");
    ec.setSubject("Black Friday Sale");
    ec.setBody("Save up to 50%");
    ec.setRecipients({"a@example.com", "b@example.com"});

    SECTION("send sets sentAt when recipients and subject set") {
        ec.send();
        REQUIRE(ec.getSentAt() > 0);
    }
    SECTION("send throws when no recipients") {
        EmailCampaign bad;
        bad.setSubject("X");
        REQUIRE_THROWS_AS(bad.send(), ECommerceException);
    }
    SECTION("send throws when subject empty") {
        EmailCampaign bad;
        bad.setRecipients({"a@example.com"});
        REQUIRE_THROWS_AS(bad.send(), ECommerceException);
    }
    SECTION("schedule sets sentAt to provided timestamp") {
        ec.schedule(12345);
        REQUIRE(ec.getSentAt() == 12345);
    }
    SECTION("schedule throws on non-positive timestamp") {
        REQUIRE_THROWS_AS(ec.schedule(0), ECommerceException);
        REQUIRE_THROWS_AS(ec.schedule(-1), ECommerceException);
    }
    SECTION("trackOpen increases openRate") {
        double before = ec.getOpenRate();
        ec.trackOpen();
        REQUIRE(ec.getOpenRate() > before);
    }
    SECTION("trackOpen caps openRate at 1.0") {
        for (int i = 0; i < 200; ++i) ec.trackOpen();
        REQUIRE(ec.getOpenRate() <= 1.0);
    }
    SECTION("describe mentions id, subject and recipient count") {
        std::string s = ec.describe();
        REQUIRE(s.find("CAMP-1") != std::string::npos);
        REQUIRE(s.find("Black Friday Sale") != std::string::npos);
        REQUIRE(s.find("rcpts=2") != std::string::npos);
    }
}
