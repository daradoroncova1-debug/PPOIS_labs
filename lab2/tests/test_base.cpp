// Unit tests for base entities: Money, Weight, PostalCode, GPSPosition, Address.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

#include <cmath>

using namespace postal;
using Catch::Approx;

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
        REQUIRE_THROWS_AS(a.add(c), PostalException);
    }
    SECTION("subtract throws on currency mismatch") {
        Money a(100, "BYN", 2), c(50, "USD", 2);
        REQUIRE_THROWS_AS(a.subtract(c), PostalException);
    }
    SECTION("convert to another currency") {
        Money a(100, "BYN", 2);
        Money usd = a.convert("USD", 0.5);
        REQUIRE(usd.getCurrencyCode() == "USD");
        REQUIRE(usd.getAmountMinor() == 50);
    }
    SECTION("format contains currency code") {
        Money m(12345, "BYN", 2);
        std::string s = m.format();
        REQUIRE(s.find("BYN") != std::string::npos);
        REQUIRE(s.find("123") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Weight
// ---------------------------------------------------------------------------
TEST_CASE("Weight conversions and categorisation", "[base][weight]") {
    SECTION("construction") {
        Weight w(500, "g", 50);
        REQUIRE(w.getGrams() == 500);
        REQUIRE(w.getTareWeight() == 50);
    }
    SECTION("add accumulates grams and tare") {
        Weight a(100, "g", 10), b(200, "g", 20);
        Weight s = a.add(b);
        REQUIRE(s.getGrams() == 300);
        REQUIRE(s.getTareWeight() == 30);
    }
    SECTION("kilograms and pounds conversion") {
        Weight w(1000, "g", 0);
        REQUIRE(w.toKilograms() == Approx(1.0).epsilon(0.001));
        REQUIRE(w.toPounds() == Approx(2.20462).epsilon(0.01));
    }
    SECTION("isHeavy threshold") {
        Weight w(500, "g", 0);
        REQUIRE(w.isHeavy(100));
        REQUIRE_FALSE(w.isHeavy(1000));
    }
    SECTION("category buckets") {
        REQUIRE(Weight(50,   "g", 0).category() == "light");
        REQUIRE(Weight(500,  "g", 0).category() == "standard");
        REQUIRE(Weight(3000, "g", 0).category() == "heavy");
        REQUIRE(Weight(15000,"g", 0).category() == "oversized");
    }
}

// ---------------------------------------------------------------------------
// PostalCode
// ---------------------------------------------------------------------------
TEST_CASE("PostalCode validation and formatting", "[base][postalcode]") {
    SECTION("construction") {
        PostalCode pc("220001", "BY", "NNNNNN");
        REQUIRE(pc.getCode() == "220001");
        REQUIRE(pc.getCountryCode() == "BY");
    }
    SECTION("validate accepts well-formed codes") {
        REQUIRE(PostalCode("220001", "BY", "NNNNNN").validate());
        REQUIRE(PostalCode("10115",  "DE", "NNNNNN").validate());
    }
    SECTION("validate rejects empty / too short / too long / letters") {
        REQUIRE_FALSE(PostalCode("",       "BY", "NNNNNN").validate());
        REQUIRE_FALSE(PostalCode("12",     "BY", "NNNNNN").validate());
        REQUIRE_FALSE(PostalCode("12345678901","BY","NNNNNN").validate());
        REQUIRE_FALSE(PostalCode("abcd",   "BY", "NNNNNN").validate());
    }
    SECTION("format strips separators") {
        PostalCode pc("220 001", "BY", "NNNNNN");
        REQUIRE(pc.format() == "220001");
    }
    SECTION("matchesCountry") {
        PostalCode pc("220001", "BY", "NNNNNN");
        REQUIRE(pc.matchesCountry("BY"));
        REQUIRE_FALSE(pc.matchesCountry("DE"));
    }
    SECTION("parse static factory strips non-digits") {
        PostalCode pc = PostalCode::parse("220-001", "BY");
        REQUIRE(pc.getCode() == "220001");
        REQUIRE(pc.getCountryCode() == "BY");
    }
}

// ---------------------------------------------------------------------------
// GPSPosition
// ---------------------------------------------------------------------------
TEST_CASE("GPSPosition geometry", "[base][gps]") {
    SECTION("construction and validity") {
        GPSPosition a(53.9, 27.56, 5.0, 0);
        REQUIRE(a.isValid());
        REQUIRE_FALSE(GPSPosition(200.0, 0, 0, 0).isValid());
        REQUIRE_FALSE(GPSPosition(0, -200.0, 0, 0).isValid());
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
        Address a("BY","Minsk region","Minsk","Lenina","12","41",
                  PostalCode("220001","BY","NNNNNN"),
                  GPSPosition(53.9, 27.56, 5, 0));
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
        Address a("BY","Minsk region","Minsk","Lenina","12","41",
                  PostalCode("220001","BY","NNNNNN"),
                  GPSPosition(53.9, 27.56, 5, 0));
        std::string s = a.format();
        REQUIRE(s.find("Minsk") != std::string::npos);
        REQUIRE(s.find("Lenina") != std::string::npos);
        REQUIRE(s.find("220001") != std::string::npos);
    }
    SECTION("isInternational compares country") {
        Address by("BY","r","c","s","1","",PostalCode("220001","BY","NNNNNN"),GPSPosition(0,0,0,0));
        Address de("DE","r","c","s","1","",PostalCode("10115","DE","NNNNNN"),GPSPosition(0,0,0,0));
        REQUIRE(by.isInternational(de));
        REQUIRE_FALSE(by.isInternational(by));
    }
    SECTION("updateField mutates known fields only") {
        Address a("BY","r","c","s","1","",PostalCode("220001","BY","NNNNNN"),GPSPosition(0,0,0,0));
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
        Address a("BY","r","c","s","1","",PostalCode("220001","BY","NNNNNN"),GPSPosition(0,0,0,0));
        REQUIRE(a.toString() == a.format());
    }
}
