// Unit tests for audit/document classes.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

#include <ctime>

using namespace postal;

static Address makeAddr(const std::string& code) {
    return Address("BY","Minsk region","Minsk","Lenina","12","41",
                   PostalCode(code,"BY","NNNNNN"),
                   GPSPosition(53.9, 27.56, 5, 0));
}

// ---------------------------------------------------------------------------
// DeliveryRecord
// ---------------------------------------------------------------------------
TEST_CASE("DeliveryRecord behaviours", "[audit][deliveryrecord]") {
    DeliveryRecord dr;
    SECTION("validate fails with null pointers") {
        REQUIRE_FALSE(dr.validate());
    }
    SECTION("validate succeeds with item, recipient, time") {
        Letter* l = new Letter(); l->setId("L");
        Recipient* r = new Recipient(); r->setId("R");
        dr.setMailItem(l);
        dr.setRecipient(r);
        dr.setDeliveredAt(std::time(nullptr));
        REQUIRE(dr.validate());
    }
    SECTION("archive delegates to mail item") {
        Letter* l = new Letter(); l->setId("L");
        dr.setMailItem(l);
        dr.archive();
        REQUIRE(l->getStatus().format().find("archived") != std::string::npos);
    }
    SECTION("archive throws on null mail item") {
        REQUIRE_THROWS_AS(dr.archive(), InvalidMailDataException);
    }
    SECTION("retrieve returns self when id matches") {
        Letter* l = new Letter(); l->setId("L-42");
        dr.setMailItem(l);
        REQUIRE(dr.retrieve("L-42") == &dr);
    }
    SECTION("retrieve throws when id does not match") {
        Letter* l = new Letter(); l->setId("L-1");
        dr.setMailItem(l);
        REQUIRE_THROWS_AS(dr.retrieve("L-999"), PostalException);
    }
    SECTION("format mentions mail item id") {
        Letter* l = new Letter(); l->setId("L-9");
        dr.setMailItem(l);
        REQUIRE(dr.format().find("L-9") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ForwardingRecord
// ---------------------------------------------------------------------------
TEST_CASE("ForwardingRecord behaviours", "[audit][forwardingrecord]") {
    ForwardingRecord fr;
    SECTION("log sets timestamp") {
        fr.log();
        REQUIRE(fr.getForwardedAt() > 0);
    }
    SECTION("validate fails without offices") {
        REQUIRE_FALSE(fr.validate());
    }
    SECTION("chain updates offices") {
        PostOffice* a = new PostOffice("1", makeAddr("220001"), {}, {}, {}, true, "MSK");
        PostOffice* b = new PostOffice("2", makeAddr("220002"), {}, {}, {}, true, "MSK");
        fr.setFromOffice(a);
        fr.setToOffice(b);
        REQUIRE(fr.validate());
        PostOffice* c = new PostOffice("3", makeAddr("220003"), {}, {}, {}, true, "MSK");
        fr.chain(c);
        REQUIRE(fr.getToOffice() == c);
        REQUIRE(fr.getFromOffice() == b);
    }
    SECTION("describe mentions mail item id or null") {
        REQUIRE(fr.describe().find("Forward") != std::string::npos);
        Letter* l = new Letter(); l->setId("L-1");
        fr.setMailItem(l);
        REQUIRE(fr.describe().find("L-1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ReturnRecord
// ---------------------------------------------------------------------------
TEST_CASE("ReturnRecord behaviours", "[audit][returnrecord]") {
    ReturnRecord rr;
    rr.setReason("recipient not found");
    rr.setReturnAddress(makeAddr("220001"));
    SECTION("process triggers returnToSender on item") {
        Letter* l = new Letter(); l->setId("L");
        rr.setMailItem(l);
        rr.process();
        REQUIRE(l->getStatus().isTerminal());
        REQUIRE(rr.getStatus() == "processed");
    }
    SECTION("process throws on null item") {
        REQUIRE_THROWS_AS(rr.process(), InvalidMailDataException);
    }
    SECTION("log updates status") {
        rr.setReason("x");
        rr.log();
        REQUIRE(rr.getStatus().find("logged") != std::string::npos);
    }
    SECTION("approve after log succeeds") {
        rr.log();
        rr.approve();
        REQUIRE(rr.getStatus() == "approved");
    }
    SECTION("approve without log throws") {
        REQUIRE_THROWS_AS(rr.approve(), PostalException);
    }
    SECTION("describe mentions reason and status") {
        rr.setReason("bad address");
        rr.setStatus("filed");
        REQUIRE(rr.describe().find("bad address") != std::string::npos);
        REQUIRE(rr.describe().find("filed") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// PostalReceipt
// ---------------------------------------------------------------------------
TEST_CASE("PostalReceipt behaviours", "[audit][receipt]") {
    PostalReceipt pr;
    SECTION("issue throws without recipient") {
        REQUIRE_THROWS_AS(pr.issue(), PostalException);
    }
    SECTION("issue assigns receipt number and date") {
        Sender* s = new Sender(); s->setId("S");
        pr.setIssuedTo(s);
        pr.issue();
        REQUIRE_FALSE(pr.getReceiptNumber().empty());
        REQUIRE(pr.getIssueDate() > 0);
    }
    SECTION("duplicate creates a copy with -DUP suffix") {
        Sender* s = new Sender(); s->setId("S");
        pr.setReceiptNumber("R-1");
        pr.setIssuedTo(s);
        PostalReceipt* dup = pr.duplicate();
        REQUIRE(dup->getReceiptNumber().find("DUP") != std::string::npos);
        REQUIRE(dup->getIssuedTo() == s);
    }
    SECTION("archive prefixes number") {
        pr.setReceiptNumber("R-1");
        pr.archive();
        REQUIRE(pr.getReceiptNumber().find("ARCH") != std::string::npos);
    }
    SECTION("describe mentions receipt number and amount") {
        pr.setReceiptNumber("R-9");
        pr.setAmountMinor(500);
        REQUIRE(pr.describe().find("R-9") != std::string::npos);
        REQUIRE(pr.describe().find("500") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// StampImpression
// ---------------------------------------------------------------------------
TEST_CASE("StampImpression behaviours", "[audit][stampimpression]") {
    StampImpression si;
    SECTION("imprint throws without stamp") {
        REQUIRE_THROWS_AS(si.imprint(), PostalException);
    }
    SECTION("imprint assigns id and timestamp") {
        Stamp* s = new Stamp(500, "std", 2024, "BY", "SN-1");
        si.setStamp(s);
        si.imprint();
        REQUIRE_FALSE(si.getImpressionId().empty());
        REQUIRE(si.getDate() > 0);
    }
    SECTION("verify false before imprint, true after") {
        Stamp* s = new Stamp(500, "std", 2024, "BY", "SN-1");
        si.setStamp(s);
        REQUIRE_FALSE(si.verify());
        si.imprint();
        REQUIRE(si.verify());
    }
    SECTION("cancel cancels the stamp") {
        Stamp* s = new Stamp(500, "std", 2024, "BY", "SN-1");
        si.setStamp(s);
        si.cancel();
        REQUIRE(si.getCancelled());
        REQUIRE(s->getSerialNumber().find("CANCELLED") != std::string::npos);
    }
    SECTION("describe mentions impression id") {
        si.setImpressionId("IMP-1");
        REQUIRE(si.describe().find("IMP-1") != std::string::npos);
    }
}
