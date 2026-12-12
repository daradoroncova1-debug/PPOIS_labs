// Unit tests for finance classes.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

using namespace postal;

// ---------------------------------------------------------------------------
// Postage
// ---------------------------------------------------------------------------
TEST_CASE("Postage calculation", "[finance][postage]") {
    Postage p(Money(0,"BYN",2), Weight(500,"g",0),
              MailCategory("letter",500,2000,"LTR"),
              DeliveryZone("Z1","local",1000,{"Minsk"}), false);
    SECTION("calculate returns positive total") {
        Money total = p.calculate();
        REQUIRE(total.getAmountMinor() > 0);
    }
    SECTION("applyDiscount reduces total") {
        Money full = p.calculate();
        Money discounted = p.applyDiscount(20);
        REQUIRE(discounted.getAmountMinor() < full.getAmountMinor());
    }
    SECTION("format reflects paid flag") {
        REQUIRE(p.format().find("[due]") != std::string::npos);
        p.setPaid(true);
        REQUIRE(p.format().find("[paid]") != std::string::npos);
    }
    SECTION("breakdown mentions category and zone") {
        REQUIRE(p.breakdown().find("letter") != std::string::npos);
        REQUIRE(p.breakdown().find("Z1") != std::string::npos);
    }
    SECTION("isPaid reflects state") {
        REQUIRE_FALSE(p.isPaid());
        p.setPaid(true);
        REQUIRE(p.isPaid());
    }
}

// ---------------------------------------------------------------------------
// Stamp
// ---------------------------------------------------------------------------
TEST_CASE("Stamp behaviours", "[finance][stamp]") {
    Stamp s(500, "standard", 2024, "BY", "SN-1");
    SECTION("isValid requires positive denomination and serial") {
        REQUIRE(s.isValid());
        s.setSerialNumber("");
        REQUIRE_FALSE(s.isValid());
    }
    SECTION("apply throws on insufficient denomination") {
        REQUIRE_THROWS_AS(s.apply(1000), InsufficientPostageException);
        REQUIRE(s.apply(500));
    }
    SECTION("calculateTotal sums denominations") {
        Stamp s1(100, "x", 2020, "BY", "1");
        Stamp s2(200, "x", 2020, "BY", "2");
        REQUIRE(Stamp::calculateTotal({&s1, &s2}) == 300);
    }
    SECTION("describe mentions denomination and series") {
        REQUIRE(s.describe().find("500") != std::string::npos);
        REQUIRE(s.describe().find("standard") != std::string::npos);
    }
    SECTION("cancel mutates serial") {
        s.cancel();
        REQUIRE(s.getSerialNumber().find("CANCELLED") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Insurance
// ---------------------------------------------------------------------------
TEST_CASE("Insurance behaviours", "[finance][insurance]") {
    Insurance ins("POL-1", 100000, 5000, std::time(nullptr), true);
    SECTION("calculatePremium updates and returns premium") {
        long long p = ins.calculatePremium(5);
        REQUIRE(p == 5000);
    }
    SECTION("calculatePremium throws on bad percentage") {
        REQUIRE_THROWS_AS(ins.calculatePremium(200), InsuranceExceededException);
        REQUIRE_THROWS_AS(ins.calculatePremium(-1), InsuranceExceededException);
    }
    SECTION("fileClaim throws on invalid policy") {
        Insurance bad("POL-X", 1000, 0, 0, false);
        REQUIRE_THROWS_AS(bad.fileClaim("x", 100), PostalException);
    }
    SECTION("fileClaim succeeds within coverage") {
        REQUIRE(ins.fileClaim("lost", 50000) == 50000);
    }
    SECTION("fileClaim throws when claim exceeds coverage") {
        REQUIRE_THROWS_AS(ins.fileClaim("lost", 5000000), InsuranceExceededException);
    }
    SECTION("payOut decreases coverage") {
        long long c0 = ins.getCoverageAmountMinor();
        REQUIRE(ins.payOut(30000) == 30000);
        REQUIRE(ins.getCoverageAmountMinor() == c0 - 30000);
    }
    SECTION("payOut throws when exceeding coverage") {
        REQUIRE_THROWS_AS(ins.payOut(5000000), InsuranceExceededException);
    }
    SECTION("validate flips valid flag based on fields") {
        Insurance empty("", 0, 0, 0, false);
        REQUIRE_FALSE(empty.validate());
        REQUIRE_FALSE(empty.getValid());
    }
    SECTION("describe mentions policy number and coverage") {
        REQUIRE(ins.describe().find("POL-1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// CustomsDeclaration
// ---------------------------------------------------------------------------
TEST_CASE("CustomsDeclaration behaviours", "[finance][customs]") {
    CustomsDeclaration cd;
    cd.setOriginCountry("BY");
    cd.setDestinationCountry("DE");
    SECTION("declare sets contents and value") {
        cd.declare("books", 30000);
        REQUIRE(cd.getContents() == "books");
        REQUIRE(cd.getDeclaredValueMinor() == 30000);
    }
    SECTION("declare throws on negative value") {
        REQUIRE_THROWS_AS(cd.declare("x", -1), InvalidMailDataException);
    }
    SECTION("applyTariff returns tariff amount") {
        cd.declare("books", 100000);
        REQUIRE(cd.applyTariff(0.1) == 10000);
    }
    SECTION("applyTariff throws on bad rate") {
        REQUIRE_THROWS_AS(cd.applyTariff(2.0), PostalException);
        REQUIRE_THROWS_AS(cd.applyTariff(-0.1), PostalException);
    }
    SECTION("validate requires non-empty fields") {
        REQUIRE_FALSE(cd.validate());
        cd.declare("books", 1000);
        REQUIRE(cd.validate());
    }
    SECTION("totalWithTariff sums value and tariff") {
        cd.declare("books", 100000);
        cd.applyTariff(0.1);
        REQUIRE(cd.totalWithTariff() == 110000);
    }
    SECTION("describe mentions contents and origin/destination") {
        cd.declare("books", 1000);
        REQUIRE(cd.describe().find("books") != std::string::npos);
        REQUIRE(cd.describe().find("BY") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// CashOnDelivery
// ---------------------------------------------------------------------------
TEST_CASE("CashOnDelivery behaviours", "[finance][cod]") {
    CashOnDelivery cod;
    cod.setAmountMinor(150000);
    cod.setPaymentMethod("cash");
    SECTION("collect sets status collected") {
        REQUIRE(cod.collect());
        REQUIRE(cod.getStatus().find("collected") == 0);
    }
    SECTION("collect throws on zero amount") {
        cod.setAmountMinor(0);
        REQUIRE_THROWS_AS(cod.collect(), PostalException);
    }
    SECTION("release after collect") {
        cod.collect();
        cod.release("Anna");
        REQUIRE(cod.getStatus().find("released") != std::string::npos);
    }
    SECTION("release before collect throws") {
        REQUIRE_THROWS_AS(cod.release("Anna"), PostalException);
    }
    SECTION("refund after collect") {
        cod.collect();
        cod.refund("Ivan");
        REQUIRE(cod.getStatus().find("refunded") != std::string::npos);
    }
    SECTION("refund before collect throws") {
        REQUIRE_THROWS_AS(cod.refund("Ivan"), PostalException);
    }
    SECTION("setStatus") {
        cod.setStatus("custom");
        REQUIRE(cod.getStatus() == "custom");
    }
    SECTION("describe mentions amount") {
        REQUIRE(cod.describe().find("150000") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Invoice
// ---------------------------------------------------------------------------
TEST_CASE("Invoice behaviours", "[finance][invoice]") {
    Invoice inv;
    inv.setInvoiceNumber("INV-1");
    SECTION("addItem accumulates total") {
        inv.addItem("postage", 1000);
        inv.addItem("insurance", 500);
        REQUIRE(inv.calculateTotal() == 1500);
    }
    SECTION("issue without recipient throws") {
        REQUIRE_THROWS_AS(inv.issue(), PostalException);
    }
    SECTION("issue sets invoice number and date") {
        Sender* s = new Sender(); s->setId("S");
        inv.setIssuedTo(s);
        inv.issue();
        REQUIRE_FALSE(inv.getInvoiceNumber().empty());
        REQUIRE(inv.getIssueDate() > 0);
    }
    SECTION("pay with mismatched amount throws") {
        Sender* s = new Sender(); s->setId("S");
        inv.setIssuedTo(s);
        inv.issue();
        inv.addItem("x", 1000);
        Payment pmt;
        pmt.setAmountMinor(999);
        REQUIRE_THROWS_AS(inv.pay(pmt), PostalException);
    }
    SECTION("pay with matching amount succeeds") {
        Sender* s = new Sender(); s->setId("S");
        inv.setIssuedTo(s);
        inv.addItem("x", 1000);
        inv.issue();
        Payment pmt;
        pmt.setAmountMinor(inv.calculateTotal());
        inv.pay(pmt);
        REQUIRE(pmt.isSuccess());
    }
    SECTION("describe mentions number and total") {
        inv.setInvoiceNumber("INV-9");
        inv.addItem("x", 1000);
        REQUIRE(inv.describe().find("INV-9") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Payment
// ---------------------------------------------------------------------------
TEST_CASE("Payment behaviours", "[finance][payment]") {
    Payment p;
    p.setAmountMinor(1000);
    p.setMethod("card");
    SECTION("process sets status and transaction id") {
        REQUIRE(p.process());
        REQUIRE(p.isSuccess());
        REQUIRE_FALSE(p.getTransactionId().empty());
        REQUIRE(p.verify());
    }
    SECTION("process throws on non-positive amount") {
        p.setAmountMinor(0);
        REQUIRE_THROWS_AS(p.process(), PostalException);
    }
    SECTION("refund after process succeeds") {
        p.process();
        REQUIRE(p.refund());
        REQUIRE_FALSE(p.isSuccess());
    }
    SECTION("refund without process throws") {
        REQUIRE_THROWS_AS(p.refund(), PostalException);
    }
    SECTION("verify is false before process") {
        REQUIRE_FALSE(p.verify());
    }
    SECTION("describe mentions amount and method") {
        p.process();
        REQUIRE(p.describe().find("1000") != std::string::npos);
        REQUIRE(p.describe().find("card") != std::string::npos);
    }
}
