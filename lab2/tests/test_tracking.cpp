// Unit tests for tracking classes.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

#include <ctime>

using namespace postal;

// ---------------------------------------------------------------------------
// TrackingNumber
// ---------------------------------------------------------------------------
TEST_CASE("TrackingNumber generation and validation", "[tracking][number]") {
    SECTION("generate produces a valid tracking number") {
        TrackingNumber tn = TrackingNumber::generate("BY");
        REQUIRE(tn.validate());
        REQUIRE_FALSE(tn.getCode().empty());
        REQUIRE(tn.getCountryCode() == "BY");
    }
    SECTION("validate fails for short codes") {
        REQUIRE_FALSE(TrackingNumber("X","F","BY",0).validate());
    }
    SECTION("format returns code and country") {
        TrackingNumber tn = TrackingNumber("ABC12345XYZ","F","BY",0);
        REQUIRE(tn.format().find("BY") != std::string::npos);
    }
    SECTION("parse returns code") {
        TrackingNumber tn = TrackingNumber("ABC12345XYZ","F","BY",0);
        REQUIRE(tn.parse() == "ABC12345XYZ");
    }
}

// ---------------------------------------------------------------------------
// DeliveryStatus
// ---------------------------------------------------------------------------
TEST_CASE("DeliveryStatus transitions", "[tracking][status]") {
    DeliveryStatus st;
    st.advance("accepted");
    REQUIRE(st.format().find("accepted") != std::string::npos);
    SECTION("advance pushes a history event") {
        st.advance("in-transit");
        st.advance("delivered");
        REQUIRE(st.isTerminal());
        REQUIRE_FALSE(st.getHistory().empty());
    }
    SECTION("revert pops the last event") {
        st.advance("in-transit");
        size_t n = st.getHistory().size();
        st.revert();
        REQUIRE(st.getHistory().size() == n - 1);
    }
    SECTION("revert with empty history is safe") {
        DeliveryStatus empty;
        REQUIRE_NOTHROW(empty.revert());
    }
    SECTION("setSignatureRequired accessible") {
        st.setSignatureRequired(true);
        REQUIRE(st.getSignatureRequired());
    }
    SECTION("logEvent adds to history") {
        TrackingEvent* ev = new TrackingEvent(std::time(nullptr), "Minsk", &st, "scanned", "op-1");
        st.logEvent(ev);
        REQUIRE(st.getLastUpdated() > 0);
    }
}

// ---------------------------------------------------------------------------
// TrackingEvent
// ---------------------------------------------------------------------------
TEST_CASE("TrackingEvent formatting", "[tracking][event]") {
    DeliveryStatus st;
    TrackingEvent ev(std::time(nullptr), "Minsk-220001", &st, "accepted", "operator-1");
    SECTION("format mentions location and description") {
        REQUIRE(ev.format().find("Minsk-220001") != std::string::npos);
        REQUIRE(ev.format().find("accepted") != std::string::npos);
    }
    SECTION("isSignificant true for delivered / lost / returned") {
        REQUIRE(ev.isSignificant() == false);
        TrackingEvent ev2(std::time(nullptr), "x", &st, "delivered to recipient", "op");
        REQUIRE(ev2.isSignificant());
    }
    SECTION("archive prefixes operator name") {
        ev.archive();
        REQUIRE(ev.getOperatorName().find("archive") != std::string::npos);
    }
    SECTION("describe matches format") {
        REQUIRE(ev.describe() == ev.format());
    }
}

// ---------------------------------------------------------------------------
// TrackingSystem
// ---------------------------------------------------------------------------
TEST_CASE("TrackingSystem subscription and history", "[tracking][system]") {
    TrackingSystem ts;
    TrackingNumber tn = TrackingNumber::generate("BY");
    SECTION("subscribe adds to subscribers") {
        ts.subscribe(tn.parse());
        REQUIRE(ts.generateReport().find("subs=1") != std::string::npos);
    }
    SECTION("unsubscribe removes") {
        ts.subscribe(tn.parse());
        ts.unsubscribe(tn.parse());
        REQUIRE(ts.generateReport().find("subs=0") != std::string::npos);
    }
    SECTION("logEvent stores event") {
        DeliveryStatus st;
        TrackingEvent* ev = new TrackingEvent(std::time(nullptr), "Minsk", &st, "scanned", "op-1");
        ts.logEvent(tn.parse(), ev);
        REQUIRE(ts.getHistory(tn.parse()).size() == 1);
        REQUIRE(ts.getCurrentStatus(tn.parse()).find("scanned") != std::string::npos);
    }
    SECTION("getHistory on unknown returns empty") {
        REQUIRE(ts.getHistory("UNKNOWN").empty());
    }
    SECTION("getCurrentStatus on unknown returns unknown") {
        REQUIRE(ts.getCurrentStatus("UNKNOWN") == "unknown");
    }
    SECTION("generateReport mentions events and subs") {
        ts.subscribe(tn.parse());
        DeliveryStatus st;
        ts.logEvent(tn.parse(), new TrackingEvent(std::time(nullptr), "x", &st, "x", "op"));
        REQUIRE(ts.generateReport().find("events=1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// NotificationService
// ---------------------------------------------------------------------------
TEST_CASE("NotificationService behaviours", "[tracking][notifications]") {
    NotificationService ns;
    Sender* s = new Sender(); s->setId("S"); s->setPhone("+375291234567");
    Recipient* r = new Recipient(); r->setId("R"); r->setPhone("+375291111111");
    SECTION("notifySender increments sentCount") {
        ns.notifySender(s, "accepted");
        REQUIRE(ns.logActivity().find("sent=1") != std::string::npos);
    }
    SECTION("notifyRecipient increments sentCount") {
        ns.notifyRecipient(r, "delivered");
        REQUIRE(ns.logActivity().find("sent=1") != std::string::npos);
    }
    SECTION("notifySender throws on null") {
        REQUIRE_THROWS_AS(ns.notifySender(nullptr, "x"), PostalException);
    }
    SECTION("notifyRecipient throws on null") {
        REQUIRE_THROWS_AS(ns.notifyRecipient(nullptr, "x"), PostalException);
    }
    SECTION("sendSMS returns true for valid phone, false for empty") {
        REQUIRE(ns.sendSMS("+375291234567", "hi"));
        REQUIRE_FALSE(ns.sendSMS("", "hi"));
        REQUIRE(ns.logActivity().find("failed=1") != std::string::npos);
    }
    SECTION("sendLetter respects address validity") {
        Address valid("BY","r","c","s","1","",PostalCode("220001","BY","NNNNNN"),GPSPosition(0,0,0,0));
        REQUIRE(ns.sendLetter(valid, "hi"));
        Address bad;
        REQUIRE_FALSE(ns.sendLetter(bad, "hi"));
    }
    SECTION("logActivity mentions sent and failed") {
        ns.notifySender(s, "x");
        REQUIRE(ns.logActivity().find("sent=") != std::string::npos);
    }
}
