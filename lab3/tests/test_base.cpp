// Модульные тесты для базовых сущностей: Money, Address, ZipCode, GPSPosition, Quantity.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;
using Catch::Approx;

// ---------------------------------------------------------------------------
// Вспомогательная функция для построения адреса
// ---------------------------------------------------------------------------
static Address makeAddr(const std::string& code) {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode(code, "BY", "NNNNNN"),
                   GPSPosition(53.9, 27.56, 5.0, 0));
}

// ---------------------------------------------------------------------------
// Money
// ---------------------------------------------------------------------------
TEST_CASE("Money arithmetic and formatting", "[base][money]") {
    SECTION("construction and basic getters") {
        Money m(100, "BYN", 2);
        REQUIRE(m.getAmountMinor() == 100);
        REQUIRE(m.getCurrencyCode() == "BYN");
        REQUIRE(m.isPositive());
    }

    SECTION("zero and negative are not positive") {
        REQUIRE_FALSE(Money(0, "BYN", 2).isPositive());
        REQUIRE_FALSE(Money(-10, "BYN", 2).isPositive());
    }

    SECTION("add happy path") {
        Money a(100, "BYN", 2), b(50, "BYN", 2);
        REQUIRE(a.add(b).getAmountMinor() == 150);
    }

    SECTION("subtract happy path") {
        Money a(100, "BYN", 2), b(30, "BYN", 2);
        REQUIRE(a.subtract(b).getAmountMinor() == 70);
    }

    SECTION("add throws on currency mismatch") {
        Money a(100, "BYN", 2), c(50, "USD", 2);
        REQUIRE_THROWS_AS(a.add(c), ECommerceException);
    }

    SECTION("subtract throws on currency mismatch") {
        Money a(100, "BYN", 2), c(50, "USD", 2);
        REQUIRE_THROWS_AS(a.subtract(c), ECommerceException);
    }

    SECTION("subtract throws on negative result") {
        Money a(10, "BYN", 2), b(50, "BYN", 2);
        REQUIRE_THROWS_AS(a.subtract(b), ECommerceException);
    }

    SECTION("convert to another currency") {
        Money a(100, "BYN", 2);
        Money usd = a.convert("USD", 0.5);
        REQUIRE(usd.getCurrencyCode() == "USD");
        REQUIRE(usd.getAmountMinor() == 50);
    }

    SECTION("convert throws on bad rate") {
        Money a(100, "BYN", 2);
        REQUIRE_THROWS_AS(a.convert("USD", 0.0), ECommerceException);
        REQUIRE_THROWS_AS(a.convert("USD", -1.0), ECommerceException);
    }

    SECTION("format contains currency code and amount") {
        Money m(12345, "BYN", 2);
        std::string s = m.format();
        REQUIRE(s.find("BYN") != std::string::npos);
        REQUIRE(s.find("123") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ZipCode
// ---------------------------------------------------------------------------
TEST_CASE("ZipCode validation and formatting", "[base][zipcode]") {
    SECTION("construction") {
        ZipCode zc("220001", "BY", "NNNNNN");
        REQUIRE(zc.getCode() == "220001");
        REQUIRE(zc.getCountryCode() == "BY");
    }

    SECTION("validate accepts well-formed codes") {
        REQUIRE(ZipCode("220001", "BY", "NNNNNN").validate());
        REQUIRE(ZipCode("10115",  "DE", "NNNNNN").validate());
    }

    SECTION("validate rejects empty / too short / too long / letters") {
        REQUIRE_FALSE(ZipCode("",            "BY", "NNNNNN").validate());
        REQUIRE_FALSE(ZipCode("12",          "BY", "NNNNNN").validate());
        REQUIRE_FALSE(ZipCode("12345678901", "BY", "NNNNNN").validate());
        REQUIRE_FALSE(ZipCode("abcd",        "BY", "NNNNNN").validate());
    }

    SECTION("format strips separators") {
        ZipCode zc("220 001", "BY", "NNNNNN");
        REQUIRE(zc.format() == "220001");
        ZipCode zc2("220-001", "BY", "NNNNNN");
        REQUIRE(zc2.format() == "220001");
    }

    SECTION("matchesCountry") {
        ZipCode zc("220001", "BY", "NNNNNN");
        REQUIRE(zc.matchesCountry("BY"));
        REQUIRE_FALSE(zc.matchesCountry("DE"));
    }

    SECTION("parse static factory strips non-digits") {
        ZipCode zc = ZipCode::parse("220-001", "BY");
        REQUIRE(zc.getCode() == "220001");
        REQUIRE(zc.getCountryCode() == "BY");
    }
}

// ---------------------------------------------------------------------------
// GPSPosition
// ---------------------------------------------------------------------------
TEST_CASE("GPSPosition geometry", "[base][gps]") {
    SECTION("construction and validity") {
        GPSPosition a(53.9, 27.56, 5.0, 0);
        REQUIRE(a.isValid());
    }

    SECTION("out-of-range lat/lon is invalid") {
        REQUIRE_FALSE(GPSPosition(200.0, 0, 0, 0).isValid());
        REQUIRE_FALSE(GPSPosition(0, -200.0, 0, 0).isValid());
        REQUIRE_FALSE(GPSPosition(-91.0, 0, 0, 0).isValid());
        REQUIRE_FALSE(GPSPosition(0, 181.0, 0, 0).isValid());
    }

    SECTION("distanceTo is zero for same point, positive otherwise") {
        GPSPosition a(53.9, 27.56, 5.0, 0);
        GPSPosition b(53.9, 27.56, 5.0, 0);
        REQUIRE(a.distanceTo(b) == Approx(0.0).margin(1.0));
        GPSPosition c(54.0, 27.66, 5.0, 0);
        REQUIRE(a.distanceTo(c) > 1000.0);
    }

    SECTION("toString contains both coordinates") {
        GPSPosition a(53.9, 27.56, 5.0, 0);
        std::string s = a.toString();
        REQUIRE(s.find("53.9") != std::string::npos);
        REQUIRE(s.find("27.56") != std::string::npos);
    }

    SECTION("bearingTo returns a value in [0, 360)") {
        GPSPosition a(53.9, 27.56, 5.0, 0);
        GPSPosition b(54.0, 27.66, 5.0, 0);
        double brng = a.bearingTo(b);
        REQUIRE(brng >= 0.0);
        REQUIRE(brng < 360.0);
    }
}

// ---------------------------------------------------------------------------
// Address
// ---------------------------------------------------------------------------
TEST_CASE("Address validation and formatting", "[base][address]") {
    SECTION("full address is valid") {
        Address a = makeAddr("220001");
        REQUIRE(a.validate());
    }

    SECTION("incomplete address is invalid") {
        Address a;
        a.setCountry("");
        a.setCity("");
        a.setStreet("");
        REQUIRE_FALSE(a.validate());
    }

    SECTION("format returns combined string") {
        Address a = makeAddr("220001");
        std::string s = a.format();
        REQUIRE(s.find("Minsk") != std::string::npos);
        REQUIRE(s.find("Lenina") != std::string::npos);
        REQUIRE(s.find("220001") != std::string::npos);
    }

    SECTION("isInternational compares country") {
        Address by = makeAddr("220001");
        Address de("DE", "r", "c", "s", "1", "",
                   ZipCode("10115", "DE", "NNNNNN"),
                   GPSPosition(0, 0, 0, 0));
        REQUIRE(by.isInternational(de));
        REQUIRE_FALSE(by.isInternational(by));
    }

    SECTION("updateField mutates known fields only") {
        Address a = makeAddr("220001");
        REQUIRE(a.updateField("city", "Gomel"));
        REQUIRE(a.getCity() == "Gomel");
        REQUIRE(a.updateField("street", "Pushkina"));
        REQUIRE(a.getStreet() == "Pushkina");
        REQUIRE(a.updateField("house", "5"));
        REQUIRE(a.getHouseNumber() == "5");
        REQUIRE(a.updateField("apartment", "10"));
        REQUIRE(a.getApartmentNumber() == "10");
        REQUIRE_FALSE(a.updateField("unknown", "x"));
    }

    SECTION("toString matches format") {
        Address a = makeAddr("220001");
        REQUIRE(a.toString() == a.format());
    }
}

// ---------------------------------------------------------------------------
// Quantity
// ---------------------------------------------------------------------------
TEST_CASE("Quantity arithmetic and formatting", "[base][quantity]") {
    SECTION("construction") {
        Quantity q(10, "pcs");
        REQUIRE(q.getAmount() == 10);
        REQUIRE(q.getUnit() == "pcs");
        REQUIRE_FALSE(q.isZero());
        REQUIRE(q.toInt() == 10);
    }

    SECTION("zero quantity is detected") {
        Quantity q(0, "pcs");
        REQUIRE(q.isZero());
        REQUIRE(q.toInt() == 0);
    }

    SECTION("add accumulates same-unit quantities") {
        Quantity a(10, "pcs"), b(5, "pcs");
        Quantity s = a.add(b);
        REQUIRE(s.getAmount() == 15);
        REQUIRE(s.getUnit() == "pcs");
    }

    SECTION("add throws on unit mismatch") {
        Quantity a(10, "pcs"), b(5, "kg");
        REQUIRE_THROWS_AS(a.add(b), ECommerceException);
    }

    SECTION("subtract happy path") {
        Quantity a(10, "pcs"), b(3, "pcs");
        Quantity d = a.subtract(b);
        REQUIRE(d.getAmount() == 7);
    }

    SECTION("subtract throws on unit mismatch") {
        Quantity a(10, "pcs"), b(3, "kg");
        REQUIRE_THROWS_AS(a.subtract(b), ECommerceException);
    }

    SECTION("subtract throws on negative result") {
        Quantity a(2, "pcs"), b(5, "pcs");
        REQUIRE_THROWS_AS(a.subtract(b), OutOfStockException);
    }

    SECTION("format contains amount and unit") {
        Quantity q(42, "pcs");
        std::string s = q.format();
        REQUIRE(s.find("42") != std::string::npos);
        REQUIRE(s.find("pcs") != std::string::npos);
    }
}
