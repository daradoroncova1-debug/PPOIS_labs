// Модульные тесты для иерархии Product и каталога: Catalog, Category, ProductReview, Rating.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;
using Catch::Approx;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
static Money priceOf(long long amount) {
    return Money(amount, "USD", 2);
}

static PhysicalProduct* makePhysical() {
    auto* p = new PhysicalProduct();
    p->setId("P1");
    p->setName("Keyboard");
    p->setDescription("Mechanical keyboard");
    p->setPrice(priceOf(5000));
    p->setInStock(10);
    p->setWeightGrams(800);
    p->setDimensions("30x15x5");
    p->setShippingClass("standard");
    return p;
}

static DigitalProduct* makeDigital() {
    auto* d = new DigitalProduct();
    d->setId("D1");
    d->setName("Ebook");
    d->setDescription("Cookbook");
    d->setPrice(priceOf(1500));
    d->setInStock(100);
    d->setDownloadUrl("https://example.com/download");
    d->setFileSizeMB(5.0);
    d->setLicense("personal");
    d->setFormat("PDF");
    return d;
}

// ---------------------------------------------------------------------------
// PhysicalProduct
// ---------------------------------------------------------------------------
TEST_CASE("PhysicalProduct behaviours", "[catalog][physical]") {
    auto* p = makePhysical();
    SECTION("calculateFinalPrice is positive and >= base price") {
        Money fp = p->calculateFinalPrice();
        REQUIRE(fp.isPositive());
        REQUIRE(fp.getAmountMinor() >= p->getPrice().getAmountMinor());
    }
    SECTION("describe mentions Physical") {
        REQUIRE(p->describe().find("Physical") != std::string::npos);
    }
    SECTION("validate is true with required fields set") {
        REQUIRE(p->validate());
    }
    SECTION("validate is false when weight missing") {
        PhysicalProduct bad;
        bad.setId("X"); bad.setName("X"); bad.setPrice(priceOf(100));
        bad.setWeightGrams(0);
        REQUIRE_FALSE(bad.validate());
    }
    SECTION("calculateShipping for domestic zone returns positive") {
        REQUIRE(p->calculateShipping("domestic") > 0);
    }
    SECTION("calculateShipping for international is higher") {
        REQUIRE(p->calculateShipping("international") > p->calculateShipping("domestic"));
    }
    SECTION("calculateShipping throws on empty zone") {
        REQUIRE_THROWS_AS(p->calculateShipping(""), ShippingUnavailableException);
    }
    SECTION("requiresSpecialHandling depends on shipping class") {
        REQUIRE_FALSE(p->requiresSpecialHandling());
        p->setShippingClass("hazardous");
        REQUIRE(p->requiresSpecialHandling());
        p->setShippingClass("oversized");
        REQUIRE(p->requiresSpecialHandling());
    }
    SECTION("assembly increases final price") {
        long long base = p->calculateFinalPrice().getAmountMinor();
        p->setRequiresAssembly(true);
        long long withAssembly = p->calculateFinalPrice().getAmountMinor();
        REQUIRE(withAssembly > base);
    }
    delete p;
}

// ---------------------------------------------------------------------------
// DigitalProduct
// ---------------------------------------------------------------------------
TEST_CASE("DigitalProduct behaviours", "[catalog][digital]") {
    auto* d = makeDigital();
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(d->calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Digital") {
        REQUIRE(d->describe().find("Digital") != std::string::npos);
    }
    SECTION("validate is true when download url present") {
        REQUIRE(d->validate());
    }
    SECTION("validate is false when download url missing") {
        DigitalProduct bad;
        bad.setId("X"); bad.setName("X"); bad.setPrice(priceOf(100));
        REQUIRE_FALSE(bad.validate());
    }
    SECTION("generateDownloadLink returns URL with token") {
        std::string link = d->generateDownloadLink("C-1");
        REQUIRE(link.find("https://example.com/download") != std::string::npos);
        REQUIRE(link.find("C-1") != std::string::npos);
    }
    SECTION("generateDownloadLink throws on empty customer id") {
        REQUIRE_THROWS_AS(d->generateDownloadLink(""), InvalidCredentialsException);
    }
    SECTION("generateDownloadLink throws when no URL set") {
        d->setDownloadUrl("");
        REQUIRE_THROWS_AS(d->generateDownloadLink("C-1"), ECommerceException);
    }
    SECTION("revokeLicense changes license to revoked") {
        d->revokeLicense("C-2");
        REQUIRE(d->getLicense().find("revoked:C-2") != std::string::npos);
    }
    SECTION("revokeLicense throws on empty customer") {
        REQUIRE_THROWS_AS(d->revokeLicense(""), InvalidCredentialsException);
    }
    delete d;
}

// ---------------------------------------------------------------------------
// SubscriptionProduct
// ---------------------------------------------------------------------------
TEST_CASE("SubscriptionProduct behaviours", "[catalog][subscription]") {
    SubscriptionProduct s;
    s.setId("S1"); s.setName("Pro Plan"); s.setPrice(priceOf(9900));
    s.setBillingCycleDays(30);
    s.setTrialPeriodDays(14);
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(s.calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Subscription") {
        REQUIRE(s.describe().find("Subscription") != std::string::npos);
    }
    SECTION("startTrial increments subscribers and returns true") {
        REQUIRE(s.startTrial("C-1"));
        REQUIRE(s.getActiveSubscribers() == 1);
    }
    SECTION("startTrial throws on empty customer") {
        REQUIRE_THROWS_AS(s.startTrial(""), InvalidCredentialsException);
    }
    SECTION("startTrial throws when no trial configured") {
        s.setTrialPeriodDays(0);
        REQUIRE_THROWS_AS(s.startTrial("C-1"), ECommerceException);
    }
    SECTION("cancel decreases subscribers count") {
        s.startTrial("C-1");
        s.cancel("C-1");
        REQUIRE(s.getActiveSubscribers() == 0);
    }
    SECTION("cancel throws when no subscribers") {
        REQUIRE_THROWS_AS(s.cancel("C-1"), ECommerceException);
    }
    SECTION("renew returns true only when auto-renew enabled") {
        REQUIRE_FALSE(s.renew("C-1"));
        s.setAutoRenew(true);
        REQUIRE(s.renew("C-1"));
    }
    SECTION("renew throws on empty customer") {
        REQUIRE_THROWS_AS(s.renew(""), InvalidCredentialsException);
    }
}

// ---------------------------------------------------------------------------
// BundledProduct
// ---------------------------------------------------------------------------
TEST_CASE("BundledProduct behaviours", "[catalog][bundle]") {
    BundledProduct b;
    b.setId("B1"); b.setName("Set"); b.setPrice(priceOf(10000));
    b.setBundleName("Starter Bundle");
    b.setBundleDiscountPercent(10);
    auto* p1 = makePhysical();
    auto* p2 = makeDigital();
    SECTION("addItem adds to bundle") {
        b.addItem(p1);
        b.addItem(p2);
        REQUIRE(b.getItems().size() == 2);
    }
    SECTION("addItem throws on null") {
        REQUIRE_THROWS_AS(b.addItem(nullptr), ProductNotFoundException);
    }
    SECTION("calculateFinalPrice applies discount to item sum") {
        b.addItem(p1);
        b.addItem(p2);
        Money fp = b.calculateFinalPrice();
        REQUIRE(fp.isPositive());
        long long sum = p1->getPrice().getAmountMinor() + p2->getPrice().getAmountMinor();
        REQUIRE(fp.getAmountMinor() < sum); // discount applied
    }
    SECTION("describe mentions Bundle") {
        b.addItem(p1);
        REQUIRE(b.describe().find("Bundle") != std::string::npos);
    }
    SECTION("validate false when no items") {
        REQUIRE_FALSE(b.validate());
    }
    SECTION("validate true when items added and base ok") {
        b.addItem(p1);
        REQUIRE(b.validate());
    }
    delete p1;
    delete p2;
}

// ---------------------------------------------------------------------------
// GiftCard
// ---------------------------------------------------------------------------
TEST_CASE("GiftCard behaviours", "[catalog][giftcard]") {
    GiftCard g;
    g.setId("G1"); g.setName("Gift 50"); g.setPrice(priceOf(5000));
    g.setAmountMinor(5000);
    g.setRedemptionCode("CODE-1");
    g.setRecipientEmail("user@example.com");
    g.setExpiresAt(std::time(nullptr) + 86400);
    SECTION("calculateFinalPrice equals nominal") {
        REQUIRE(g.calculateFinalPrice().getAmountMinor() == 5000);
    }
    SECTION("describe mentions GiftCard") {
        REQUIRE(g.describe().find("GiftCard") != std::string::npos);
    }
    SECTION("redeem with correct code succeeds") {
        REQUIRE(g.redeem("CODE-1"));
        REQUIRE(g.getRedeemed());
    }
    SECTION("redeem with wrong code throws") {
        REQUIRE_THROWS_AS(g.redeem("WRONG"), InvalidCouponException);
    }
    SECTION("redeem twice throws") {
        g.redeem("CODE-1");
        REQUIRE_THROWS_AS(g.redeem("CODE-1"), ECommerceException);
    }
    SECTION("checkBalance returns nominal before redeem, 0 after") {
        REQUIRE(g.checkBalance() == 5000);
        g.redeem("CODE-1");
        REQUIRE(g.checkBalance() == 0);
    }
}

// ---------------------------------------------------------------------------
// PerishableProduct
// ---------------------------------------------------------------------------
TEST_CASE("PerishableProduct behaviours", "[catalog][perishable]") {
    PerishableProduct p;
    p.setId("PER1"); p.setName("Yogurt"); p.setPrice(priceOf(200));
    p.setExpiryTimestamp(std::time(nullptr) + 86400);
    p.setBatchNumber("BATCH-100");
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(p.calculateFinalPrice().isPositive());
    }
    SECTION("cold chain increases final price") {
        long long base = p.calculateFinalPrice().getAmountMinor();
        p.setRequiresColdChain(true);
        REQUIRE(p.calculateFinalPrice().getAmountMinor() > base);
    }
    SECTION("describe mentions Perishable") {
        REQUIRE(p.describe().find("Perishable") != std::string::npos);
    }
    SECTION("validate false with no expiry") {
        PerishableProduct bad;
        bad.setId("X"); bad.setName("X"); bad.setPrice(priceOf(100));
        REQUIRE_FALSE(bad.validate());
    }
    SECTION("validate true with required fields") {
        REQUIRE(p.validate());
    }
    SECTION("checkFreshness true when future expiry") {
        REQUIRE(p.checkFreshness());
    }
    SECTION("checkFreshness false when past expiry") {
        p.setExpiryTimestamp(std::time(nullptr) - 100);
        REQUIRE_FALSE(p.checkFreshness());
    }
    SECTION("requiresColdChainTransport mirrors flag") {
        p.setRequiresColdChain(true);
        REQUIRE(p.requiresColdChainTransport());
    }
}

// ---------------------------------------------------------------------------
// FragileProduct
// ---------------------------------------------------------------------------
TEST_CASE("FragileProduct behaviours", "[catalog][fragile]") {
    FragileProduct f;
    f.setId("F1"); f.setName("Glass"); f.setPrice(priceOf(1000));
    f.setPackagingLevel(3);
    f.setHandlingInstructions("handle with care");
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(f.calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Fragile") {
        REQUIRE(f.describe().find("Fragile") != std::string::npos);
    }
    SECTION("insurance adds to final price when required") {
        long long base = f.calculateFinalPrice().getAmountMinor();
        f.setInsuranceRequired(true);
        f.setInsuranceAmountMinor(10000);
        REQUIRE(f.calculateFinalPrice().getAmountMinor() > base);
    }
    SECTION("calculateInsurance returns zero when not required") {
        REQUIRE(f.calculateInsurance() == 0);
        f.setInsuranceRequired(true);
        f.setInsuranceAmountMinor(10000);
        REQUIRE(f.calculateInsurance() == 1000);
    }
    SECTION("validatePackaging true when level>=3 and instructions present") {
        REQUIRE(f.validatePackaging());
        f.setPackagingLevel(2);
        REQUIRE_FALSE(f.validatePackaging());
        f.setPackagingLevel(3);
        f.setHandlingInstructions("");
        REQUIRE_FALSE(f.validatePackaging());
    }
}

// ---------------------------------------------------------------------------
// LargeItem
// ---------------------------------------------------------------------------
TEST_CASE("LargeItem behaviours", "[catalog][largeitem]") {
    LargeItem l;
    l.setId("L1"); l.setName("Sofa"); l.setPrice(priceOf(50000));
    l.setWeightClass("heavy");
    l.setDeliveryFee(3000);
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(l.calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Large") {
        REQUIRE(l.describe().find("Large") != std::string::npos);
    }
    SECTION("team delivery increases final price") {
        long long base = l.calculateFinalPrice().getAmountMinor();
        l.setDeliveryRequiresTeam(true);
        REQUIRE(l.calculateFinalPrice().getAmountMinor() > base);
    }
    SECTION("installation included adds fee") {
        REQUIRE(l.calculateInstallationFee() == 0);
        l.setInstallationIncluded(true);
        REQUIRE(l.calculateInstallationFee() == 5000);
    }
    SECTION("scheduleDelivery with valid slot returns true") {
        REQUIRE(l.scheduleDelivery(1000));
    }
    SECTION("scheduleDelivery throws on bad slot") {
        REQUIRE_THROWS_AS(l.scheduleDelivery(0), ECommerceException);
        REQUIRE_THROWS_AS(l.scheduleDelivery(-1), ECommerceException);
    }
}

// ---------------------------------------------------------------------------
// CustomMadeProduct
// ---------------------------------------------------------------------------
TEST_CASE("CustomMadeProduct behaviours", "[catalog][custom]") {
    CustomMadeProduct c;
    c.setId("C1"); c.setName("Tailored Suit"); c.setPrice(priceOf(30000));
    c.setProductionTimeDays(14);
    c.setCustomSpecs("navy wool");
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(c.calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Custom") {
        REQUIRE(c.describe().find("Custom") != std::string::npos);
    }
    SECTION("validate false with no production time") {
        CustomMadeProduct bad;
        bad.setId("X"); bad.setName("X"); bad.setPrice(priceOf(100));
        REQUIRE_FALSE(bad.validate());
    }
    SECTION("validate true with required fields") {
        REQUIRE(c.validate());
    }
    SECTION("collectDeposit returns 0 when not required") {
        REQUIRE(c.collectDeposit() == 0);
    }
    SECTION("collectDeposit returns amount when required") {
        c.setDepositRequired(true);
        c.setDepositAmountMinor(5000);
        REQUIRE(c.collectDeposit() == 5000);
    }
    SECTION("collectDeposit throws on bad amount") {
        c.setDepositRequired(true);
        c.setDepositAmountMinor(0);
        REQUIRE_THROWS_AS(c.collectDeposit(), ECommerceException);
    }
    SECTION("startProduction sets flag") {
        c.startProduction();
        REQUIRE(c.getProductionStarted());
    }
    SECTION("startProduction throws when already started") {
        c.startProduction();
        REQUIRE_THROWS_AS(c.startProduction(), ECommerceException);
    }
}

// ---------------------------------------------------------------------------
// RefurbishedProduct
// ---------------------------------------------------------------------------
TEST_CASE("RefurbishedProduct behaviours", "[catalog][refurbished]") {
    RefurbishedProduct r;
    r.setId("R1"); r.setName("Refurb Phone"); r.setPrice(priceOf(20000));
    r.setOriginalDefect("battery");
    r.setRefurbishmentDate(std::time(nullptr));
    r.setWarrantyMonths(6);
    SECTION("calculateFinalPrice is positive") {
        REQUIRE(r.calculateFinalPrice().isPositive());
    }
    SECTION("describe mentions Refurbished") {
        REQUIRE(r.describe().find("Refurbished") != std::string::npos);
    }
    SECTION("certified adds premium to final price") {
        long long uncert = r.calculateFinalPrice().getAmountMinor();
        r.setCertified(true);
        long long cert = r.calculateFinalPrice().getAmountMinor();
        REQUIRE(cert > uncert);
    }
    SECTION("validateCertification requires certified + warranty + date") {
        REQUIRE_FALSE(r.validateCertification()); // not certified
        r.setCertified(true);
        REQUIRE(r.validateCertification());
        r.setWarrantyMonths(0);
        REQUIRE_FALSE(r.validateCertification());
    }
}

// ---------------------------------------------------------------------------
// Catalog
// ---------------------------------------------------------------------------
TEST_CASE("Catalog behaviours", "[catalog][catalog]") {
    Catalog cat;
    cat.setId("CAT-1");
    cat.setName("Main Catalog");
    SECTION("addCategory appends") {
        auto* c = new Category();
        c->setId("C-1");
        cat.addCategory(c);
        REQUIRE(cat.getCategories().size() == 1);
    }
    SECTION("addCategory throws on null") {
        REQUIRE_THROWS_AS(cat.addCategory(nullptr), ECommerceException);
    }
    SECTION("removeCategory removes by id") {
        auto* c = new Category();
        c->setId("C-1");
        cat.addCategory(c);
        cat.removeCategory("C-1");
        REQUIRE(cat.getCategories().empty());
    }
    SECTION("removeCategory throws when not found") {
        REQUIRE_THROWS_AS(cat.removeCategory("missing"), ECommerceException);
    }
    SECTION("listProducts aggregates from categories") {
        auto* c = new Category();
        c->setId("C-1");
        c->addProduct(makePhysical());
        cat.addCategory(c);
        REQUIRE(cat.listProducts().size() == 1);
    }
    SECTION("describe mentions name and category count") {
        auto* c = new Category();
        c->setId("C-1");
        cat.addCategory(c);
        std::string s = cat.describe();
        REQUIRE(s.find("Main Catalog") != std::string::npos);
        REQUIRE(s.find("1 categories") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Category
// ---------------------------------------------------------------------------
TEST_CASE("Category behaviours", "[catalog][category]") {
    Category cat;
    cat.setId("C-1");
    cat.setName("Electronics");
    SECTION("addProduct appends") {
        cat.addProduct(makePhysical());
        REQUIRE(cat.getProducts().size() == 1);
    }
    SECTION("addProduct throws on null") {
        REQUIRE_THROWS_AS(cat.addProduct(nullptr), ProductNotFoundException);
    }
    SECTION("removeProduct removes by id") {
        auto* p = makePhysical();
        cat.addProduct(p);
        cat.removeProduct("P1");
        REQUIRE(cat.getProducts().empty());
    }
    SECTION("removeProduct throws when not found") {
        REQUIRE_THROWS_AS(cat.removeProduct("missing"), ProductNotFoundException);
    }
    SECTION("getSubcategories returns empty vector") {
        REQUIRE(cat.getSubcategories().empty());
    }
    SECTION("describe mentions name, id and product count") {
        cat.addProduct(makePhysical());
        std::string s = cat.describe();
        REQUIRE(s.find("Electronics") != std::string::npos);
        REQUIRE(s.find("C-1") != std::string::npos);
        REQUIRE(s.find("1 products") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ProductReview
// ---------------------------------------------------------------------------
TEST_CASE("ProductReview behaviours", "[catalog][review]") {
    ProductReview r;
    r.setId("RV-1");
    r.setRating(5);
    r.setComment("Great product");
    SECTION("edit replaces comment") {
        r.edit("Updated comment");
        REQUIRE(r.getComment() == "Updated comment");
    }
    SECTION("edit throws on empty comment") {
        REQUIRE_THROWS_AS(r.edit(""), InvalidReviewException);
    }
    SECTION("markHelpful increments count") {
        REQUIRE(r.getHelpfulCount() == 0);
        r.markHelpful();
        r.markHelpful();
        REQUIRE(r.getHelpfulCount() == 2);
    }
    SECTION("describe mentions id and rating") {
        std::string s = r.describe();
        REQUIRE(s.find("RV-1") != std::string::npos);
        REQUIRE(s.find("5") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Rating
// ---------------------------------------------------------------------------
TEST_CASE("Rating behaviours", "[catalog][rating]") {
    Rating r;
    r.setProductId("P-1");
    SECTION("update increases votes and computes average") {
        r.update(5);
        REQUIRE(r.getTotalVotes() == 1);
        REQUIRE(r.getAverage() == Approx(5.0).epsilon(0.001));
    }
    SECTION("update throws on bad score") {
        REQUIRE_THROWS_AS(r.update(0), InvalidReviewException);
        REQUIRE_THROWS_AS(r.update(6), InvalidReviewException);
    }
    SECTION("multiple updates yield weighted average") {
        r.update(5);
        r.update(3);
        // (5 + 3) / 2 = 4
        REQUIRE(r.getAverage() == Approx(4.0).epsilon(0.001));
        REQUIRE(r.getTotalVotes() == 2);
    }
    SECTION("describe mentions product id and votes") {
        r.update(4);
        std::string s = r.describe();
        REQUIRE(s.find("P-1") != std::string::npos);
        REQUIRE(s.find("votes=1") != std::string::npos);
    }
}
