// Модульные тесты для Shipment, ShippingMethod, StandardShipping, ExpressShipping, Pickup, TrackingInfo.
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

static Shipment* makeShipment() {
    auto* s = new Shipment();
    s->setId("SH-1");
    s->setCarrier("DHL");
    s->setStatus("created");
    Order* o = new Order();
    o->setId("ORD-1");
    s->setOrder(o);
    return s;
}

// ---------------------------------------------------------------------------
// Shipment
// ---------------------------------------------------------------------------
TEST_CASE("Shipment state transitions", "[shipping][shipment]") {
    SECTION("ship happy path sets status and tracking") {
        auto* s = makeShipment();
        s->ship();
        REQUIRE(s->getStatus() == "shipped");
        REQUIRE(s->getShippedAt() > 0);
        REQUIRE_FALSE(s->getTrackingNumber().empty());
        delete s;
    }
    SECTION("ship throws on null order") {
        Shipment s;
        s.setStatus("created");
        REQUIRE_THROWS_AS(s.ship(), ECommerceException);
    }
    SECTION("ship throws when already shipped") {
        auto* s = makeShipment();
        s->setStatus("shipped");
        REQUIRE_THROWS_AS(s->ship(), ECommerceException);
        delete s;
    }
    SECTION("updateStatus replaces status") {
        Shipment s;
        s.updateStatus("in-transit");
        REQUIRE(s.getStatus() == "in-transit");
    }
    SECTION("updateStatus throws on empty status") {
        Shipment s;
        REQUIRE_THROWS_AS(s.updateStatus(""), ECommerceException);
    }
    SECTION("deliver transitions shipped to delivered") {
        Shipment s;
        s.setStatus("shipped");
        s.deliver();
        REQUIRE(s.getStatus() == "delivered");
        REQUIRE(s.getDeliveredAt() > 0);
    }
    SECTION("deliver transitions in-transit to delivered") {
        Shipment s;
        s.setStatus("in-transit");
        s.deliver();
        REQUIRE(s.getStatus() == "delivered");
    }
    SECTION("deliver throws when not in transit") {
        Shipment s;
        s.setStatus("created");
        REQUIRE_THROWS_AS(s.deliver(), ECommerceException);
    }
    SECTION("markLost sets lost status with reason") {
        Shipment s;
        s.markLost("stolen");
        REQUIRE(s.getStatus().find("lost:stolen") != std::string::npos);
    }
    SECTION("describe mentions id, carrier and status") {
        Shipment s;
        s.setId("SH-1");
        s.setCarrier("DHL");
        s.setStatus("shipped");
        std::string d = s.describe();
        REQUIRE(d.find("SH-1") != std::string::npos);
        REQUIRE(d.find("DHL") != std::string::npos);
        REQUIRE(d.find("shipped") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// StandardShipping
// ---------------------------------------------------------------------------
TEST_CASE("StandardShipping behaviours", "[shipping][standard]") {
    StandardShipping s;
    s.setName("Ground");
    s.setBaseRateMinor(2000);
    s.setEstimatedDays(7);
    s.setMaxWeightGrams(30000);
    s.setZone("domestic");

    SECTION("calculateRate returns base + weight/100") {
        REQUIRE(s.calculateRate(1000) == 2010);
    }
    SECTION("calculateRate throws when overweight") {
        REQUIRE_THROWS_AS(s.calculateRate(40000), ShippingUnavailableException);
    }
    SECTION("calculateRate for zero weight returns base rate") {
        REQUIRE(s.calculateRate(0) == 2000);
    }
    SECTION("describe mentions Standard, zone and days") {
        std::string d = s.describe();
        REQUIRE(d.find("Standard") != std::string::npos);
        REQUIRE(d.find("domestic") != std::string::npos);
        REQUIRE(d.find("7d") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ExpressShipping
// ---------------------------------------------------------------------------
TEST_CASE("ExpressShipping behaviours", "[shipping][express]") {
    ExpressShipping e;
    e.setName("Express");
    e.setBaseRateMinor(3000);
    e.setEstimatedDays(2);
    e.setOvernight(false);

    SECTION("calculateRate returns positive value") {
        REQUIRE(e.calculateRate(1000) > 0);
    }
    SECTION("calculateRate is higher than base") {
        REQUIRE(e.calculateRate(1000) > e.getBaseRateMinor());
    }
    SECTION("overnight increases rate") {
        long long twoDay = e.calculateRate(1000);
        e.setOvernight(true);
        long long overnight = e.calculateRate(1000);
        REQUIRE(overnight > twoDay);
    }
    SECTION("isOvernight reflects the flag") {
        REQUIRE_FALSE(e.isOvernight());
        e.setOvernight(true);
        REQUIRE(e.isOvernight());
    }
    SECTION("describe mentions Express and ON/2DAY") {
        std::string d = e.describe();
        REQUIRE(d.find("Express") != std::string::npos);
        REQUIRE(d.find("2DAY") != std::string::npos);
        e.setOvernight(true);
        REQUIRE(e.describe().find("ON") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Pickup
// ---------------------------------------------------------------------------
TEST_CASE("Pickup behaviours", "[shipping][pickup]") {
    Pickup p;
    p.setName("Self-pickup");
    p.setEstimatedDays(1);
    p.setStoreLocation(makeAddr());

    SECTION("calculateRate always returns zero") {
        REQUIRE(p.calculateRate(0) == 0);
        REQUIRE(p.calculateRate(5000) == 0);
    }
    SECTION("schedulePickup with valid slot returns true") {
        REQUIRE(p.schedulePickup(1000));
        REQUIRE(p.getReadyAt() == 1000);
    }
    SECTION("schedulePickup throws on non-positive slot") {
        REQUIRE_THROWS_AS(p.schedulePickup(0), ECommerceException);
        REQUIRE_THROWS_AS(p.schedulePickup(-1), ECommerceException);
    }
    SECTION("describe mentions Pickup and store location") {
        std::string d = p.describe();
        REQUIRE(d.find("Pickup") != std::string::npos);
        REQUIRE(d.find("Minsk") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// TrackingInfo
// ---------------------------------------------------------------------------
TEST_CASE("TrackingInfo behaviours", "[shipping][tracking]") {
    TrackingInfo t;
    t.setTrackingNumber("TRK-1");
    t.setStatus("in-transit");

    SECTION("addEvent appends and updates location") {
        GPSPosition loc(53.9, 27.56, 5.0, 0);
        t.addEvent("picked up", loc);
        REQUIRE(t.getEvents().size() == 1);
        REQUIRE(t.getCurrentLocation().getLatitude() == Approx(53.9));
        REQUIRE(t.getLastUpdate() > 0);
    }
    SECTION("addEvent throws on empty event") {
        GPSPosition loc(53.9, 27.56, 5.0, 0);
        REQUIRE_THROWS_AS(t.addEvent("", loc), ECommerceException);
    }
    SECTION("getCurrentStatus returns status") {
        REQUIRE(t.getCurrentStatus() == "in-transit");
    }
    SECTION("estimateDelivery returns future timestamp") {
        t.setLastUpdate(1000);
        long long est = t.estimateDelivery();
        REQUIRE(est == 1000 + 86400 * 3);
    }
    SECTION("describe mentions tracking number and status") {
        std::string d = t.describe();
        REQUIRE(d.find("TRK-1") != std::string::npos);
        REQUIRE(d.find("in-transit") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ShippingMethod (abstract) — tested via StandardShipping
// ---------------------------------------------------------------------------
TEST_CASE("ShippingMethod base class via StandardShipping", "[shipping][method]") {
    StandardShipping s;
    s.setBaseRateMinor(1000);
    s.setMaxWeightGrams(100000); // large enough to avoid overweight throw
    SECTION("calculateRate computes base + weight/100") {
        REQUIRE(s.calculateRate(500) == 1005);
    }
    SECTION("getters and setters for name and estimated days") {
        s.setName("Ground");
        s.setEstimatedDays(5);
        REQUIRE(s.getName() == "Ground");
        REQUIRE(s.getEstimatedDays() == 5);
    }
    SECTION("describe is overridden in subclass") {
        s.setZone("Z1");
        s.setEstimatedDays(3);
        REQUIRE(s.describe().find("Standard") != std::string::npos);
    }
}
