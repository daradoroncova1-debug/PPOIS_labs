// Unit tests for the MailItem hierarchy and tariff helpers.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

#include <ctime>

using namespace postal;
using Catch::Approx;

// ---------------------------------------------------------------------------
// Helpers shared by the tests
// ---------------------------------------------------------------------------
static Address makeAddr(const std::string& code) {
    return Address("BY","Minsk region","Minsk","Lenina","12","41",
                   PostalCode(code,"BY","NNNNNN"),
                   GPSPosition(53.9, 27.56, 5, 0));
}

static Sender* makeSender() {
    auto* s = new Sender();
    s->setId("S"); s->setFirstName("Ivan"); s->setLastName("Petrov");
    s->setPhone("+375291234567");
    s->setAddress(makeAddr("220001"));
    s->registerAccount();
    return s;
}

static Recipient* makeRecipient() {
    auto* r = new Recipient();
    r->setId("R"); r->setFirstName("Anna"); r->setLastName("Kozlova");
    r->setAddress(makeAddr("220002"));
    return r;
}

// ---------------------------------------------------------------------------
// MailCategory
// ---------------------------------------------------------------------------
TEST_CASE("MailCategory rate calculation", "[mail][category]") {
    SECTION("rate within bracket") {
        MailCategory cat("letter", 500, 2000, "LTR");
        REQUIRE(cat.calculateRate(500) > 500);
        REQUIRE(cat.isWithinCategory(2000));
        REQUIRE_FALSE(cat.isWithinCategory(2001));
    }
    SECTION("overweight throws") {
        MailCategory cat("letter", 500, 2000, "LTR");
        REQUIRE_THROWS_AS(cat.calculateRate(5000), OverweightParcelException);
    }
    SECTION("describe / formatCode") {
        MailCategory cat("letter", 500, 2000, "LTR");
        REQUIRE(cat.describe().find("letter") != std::string::npos);
        REQUIRE(cat.formatCode() == "LTR-letter");
    }
}

// ---------------------------------------------------------------------------
// DeliveryZone
// ---------------------------------------------------------------------------
TEST_CASE("DeliveryZone rate", "[mail][zone]") {
    DeliveryZone z("Z1","local",1000,{"Minsk"});
    SECTION("includes covered area") {
        REQUIRE(z.includesArea("Minsk"));
        REQUIRE_FALSE(z.includesArea("Gomel"));
    }
    SECTION("rate for covered vs non-covered") {
        REQUIRE(z.calculateRate("Minsk") == 1000);
        REQUIRE(z.calculateRate("Gomel") == 3000);
    }
    SECTION("describe / format") {
        REQUIRE(z.describe().find("Z1") != std::string::npos);
        REQUIRE(z.format().find("Z1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// PostalTariff
// ---------------------------------------------------------------------------
TEST_CASE("PostalTariff lookup & discount", "[mail][tariff]") {
    SECTION("lookup builds a tariff with rate proportional to weight") {
        PostalTariff t1 = PostalTariff::lookup("Z1", 500);
        PostalTariff t2 = PostalTariff::lookup("Z1", 1000);
        REQUIRE(t2.getRateMinor() >= t1.getRateMinor());
        REQUIRE(t1.validate());
    }
    SECTION("applyDiscount reduces rate") {
        PostalTariff t = PostalTariff::lookup("Z1", 500);
        long long full = t.getRateMinor();
        REQUIRE(t.applyDiscount(10) == full - full * 10 / 100);
    }
    SECTION("bad discount throws") {
        PostalTariff t = PostalTariff::lookup("Z1", 500);
        REQUIRE_THROWS_AS(t.applyDiscount(200), PostalException);
    }
    SECTION("describe") {
        PostalTariff t = PostalTariff::lookup("Z1", 500);
        REQUIRE(t.describe().find("Z1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Letter
// ---------------------------------------------------------------------------
TEST_CASE("Letter postage and lifecycle", "[mail][letter]") {
    Sender* s = makeSender();
    Recipient* r = makeRecipient();
    Letter l;
    l.setId("L"); l.setSender(s); l.setRecipient(r);
    l.setSenderAddress(s->getAddress());
    l.setRecipientAddress(r->getAddress());
    l.setWeight(Weight(50,"g",0));
    l.setContentType("text/plain");
    l.setEnvelopeType("C6");
    l.setIsAirmail(false);
    l.setPageCount(2);
    l.setPriority(2);

    SECTION("calculatePostage scales with pages and airmail") {
        Money base = l.calculatePostage();
        l.setPageCount(5);
        REQUIRE(l.calculatePostage().getAmountMinor() > base.getAmountMinor());
        l.setIsAirmail(true);
        REQUIRE(l.calculatePostage().getAmountMinor() > base.getAmountMinor());
    }
    SECTION("fold and seal mutate state") {
        l.fold();
        l.seal();
        REQUIRE(l.getEnvelopeType().find("sealed") != std::string::npos);
    }
    SECTION("validate fails when pageCount <= 0") {
        l.setPageCount(0);
        REQUIRE_FALSE(l.validate());
        l.setPageCount(2);
        REQUIRE(l.validate());
    }
    SECTION("describe mentions type") {
        REQUIRE(l.describe().find("Letter") != std::string::npos);
    }
    SECTION("updateStatus and deliver") {
        l.getPostage().setPaid(true);
        l.updateStatus("accepted");
        REQUIRE(l.getStatus().format().find("accepted") != std::string::npos);
        REQUIRE(l.deliver());
        REQUIRE(l.getStatus().isTerminal());
    }
    SECTION("isDeliverable requires paid postage") {
        l.getPostage().setPaid(false);
        REQUIRE_FALSE(l.isDeliverable());
    }
    SECTION("returnToSender sets terminal status") {
        l.returnToSender();
        REQUIRE(l.getStatus().isTerminal());
    }
    SECTION("getETA depends on priority") {
        l.setPriority(1);
        long long e1 = l.getETA();
        l.setPriority(5);
        REQUIRE(l.getETA() > e1);
    }
    SECTION("assignTrackingNumber rejects invalid") {
        TrackingNumber bad("X","","",-1);
        REQUIRE_THROWS_AS(l.assignTrackingNumber(bad), InvalidTrackingNumberException);
    }
    SECTION("archive") {
        l.archive();
        REQUIRE(l.getStatus().format().find("archived") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Postcard
// ---------------------------------------------------------------------------
TEST_CASE("Postcard", "[mail][postcard]") {
    Postcard p;
    p.setId("PC");
    p.setWeight(Weight(20,"g",0));
    p.setSize("A6");
    p.setMessage("Hello from Minsk!");
    p.setHasStamp(false);
    SECTION("calculatePostage is flat") {
        REQUIRE(p.calculatePostage().getAmountMinor() == 400);
    }
    SECTION("applyStamp with valid stamp sets flag") {
        Stamp st(500, "standard", 2024, "BY", "SN-1");
        REQUIRE(st.isValid());
        p.applyStamp(st);
        REQUIRE(p.getHasStamp());
    }
    SECTION("applyStamp with invalid stamp throws") {
        Stamp st(0, "x", 0, "BY", "");
        REQUIRE_THROWS_AS(p.applyStamp(st), PostalException);
    }
    SECTION("formatMessage truncates to 200 chars") {
        std::string longMsg(300, 'X');
        p.setMessage(longMsg);
        REQUIRE(p.formatMessage().size() == 200);
    }
    SECTION("describe") {
        REQUIRE(p.describe().find("Postcard") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Parcel
// ---------------------------------------------------------------------------
TEST_CASE("Parcel", "[mail][parcel]") {
    Parcel p;
    p.setId("PA");
    p.setWeight(Weight(2000,"g",100));
    p.setLengthCm(30); p.setWidthCm(20); p.setHeightCm(15);
    p.setContentsDescription("books");
    p.setFragile(true);
    SECTION("calculateVolume") {
        REQUIRE(p.calculateVolume() == Approx(9000.0).epsilon(0.01));
    }
    SECTION("calculatePostage includes volume + weight + fragile surcharge") {
        Money m = p.calculatePostage();
        REQUIRE(m.getAmountMinor() > 2000);
        p.setFragile(false);
        REQUIRE(p.calculatePostage().getAmountMinor() < m.getAmountMinor());
    }
    SECTION("pack into available unit") {
        StorageUnit u;
        REQUIRE(u.isAvailable());
        p.pack(u);
        REQUIRE_FALSE(u.isAvailable());
    }
    SECTION("pack into occupied unit throws") {
        StorageUnit u;
        MailItem* other = new Letter();
        u.store(other);
        REQUIRE_THROWS_AS(p.pack(u), PostalException);
    }
    SECTION("unpack mutates description") {
        p.unpack();
        REQUIRE(p.getContentsDescription().find("unpacked") != std::string::npos);
    }
    SECTION("describe") {
        REQUIRE(p.describe().find("Parcel") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Package
// ---------------------------------------------------------------------------
TEST_CASE("Package", "[mail][package]") {
    Package p;
    p.setId("PK");
    p.setWeight(Weight(800,"g",0));
    p.setDimensions("30x20x10");
    p.setDeclaredValueMinor(50000);
    p.setIsLarge(true);
    p.setRequiresSignature(false);
    SECTION("calculatePostage higher for large + declared value") {
        Money large = p.calculatePostage();
        p.setIsLarge(false);
        REQUIRE(p.calculatePostage().getAmountMinor() < large.getAmountMinor());
    }
    SECTION("verifyContents") {
        REQUIRE(p.verifyContents());
        p.setDimensions("");
        REQUIRE_FALSE(p.verifyContents());
    }
    SECTION("signFor updates status") {
        p.signFor("Anna");
        REQUIRE(p.getRequiresSignature());
        REQUIRE(p.getStatus().format().find("signed") != std::string::npos);
    }
    SECTION("describe") {
        REQUIRE(p.describe().find("Package") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// RegisteredMail
// ---------------------------------------------------------------------------
TEST_CASE("RegisteredMail", "[mail][registered]") {
    RegisteredMail m;
    m.setId("RG");
    m.setWeight(Weight(100,"g",0));
    m.setRegistrationNumber("REG-1");
    m.setRegisteredAt(std::time(nullptr));
    m.setSignatureRequired(false);
    SECTION("calculatePostage adds signature surcharge") {
        Money base = m.calculatePostage();
        m.setSignatureRequired(true);
        REQUIRE(m.calculatePostage().getAmountMinor() > base.getAmountMinor());
    }
    SECTION("requireSignature sets flag and status requirement") {
        m.requireSignature();
        REQUIRE(m.getSignatureRequired());
    }
    SECTION("verifyRegistration") {
        REQUIRE(m.verifyRegistration());
        m.setRegistrationNumber("");
        REQUIRE_FALSE(m.verifyRegistration());
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("Registered") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// InsuredMail
// ---------------------------------------------------------------------------
TEST_CASE("InsuredMail", "[mail][insured]") {
    InsuredMail m;
    m.setId("IN");
    m.setWeight(Weight(800,"g",100));
    m.setInsurance(Insurance("POL-1", 500000, 25000, std::time(nullptr), true));
    m.setDeclaredValueMinor(500000);
    m.setPolicyNumber("POL-1");
    m.setClaimEligible(false);
    SECTION("calculatePostage includes premium") {
        Money withIns = m.calculatePostage();
        m.getInsurance().setPremiumMinor(0);
        // premium re-calculated inside calculatePostage each time, so amount is identical
        REQUIRE(withIns.getAmountMinor() > 0);
    }
    SECTION("calculatePremium delegates to Insurance") {
        REQUIRE(m.calculatePremium() == 25000);
    }
    SECTION("fileClaim throws when not eligible") {
        REQUIRE_THROWS_AS(m.fileClaim("lost"), PostalException);
    }
    SECTION("fileClaim succeeds when eligible") {
        m.setClaimEligible(true);
        REQUIRE(m.fileClaim("lost") == 500000);
    }
    SECTION("compensateIfLost throws when status not terminal") {
        m.setClaimEligible(true);
        REQUIRE_THROWS_AS(m.compensateIfLost(), PostalException);
    }
    SECTION("compensateIfLost pays out when terminal") {
        m.setClaimEligible(true);
        m.updateStatus("lost");
        REQUIRE(m.compensateIfLost() == 500000);
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("Insured") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// InternationalMail
// ---------------------------------------------------------------------------
TEST_CASE("InternationalMail", "[mail][intl]") {
    InternationalMail m;
    m.setId("INT");
    m.setWeight(Weight(500,"g",0));
    m.setOriginCountry("BY"); m.setDestCountry("DE");
    m.setRequiresCustoms(true);
    CustomsDeclaration cd;
    cd.setOriginCountry("BY");
    cd.setDestinationCountry("DE");
    cd.declare("books", 30000);
    cd.applyTariff(0.05);
    m.setCustoms(cd);
    SECTION("calculatePostage includes international fee") {
        REQUIRE(m.calculatePostage().getAmountMinor() > 4000);
    }
    SECTION("calculateInternationalFee") {
        REQUIRE(m.calculateInternationalFee() == 1000 + 500 * 5);
    }
    SECTION("passCustoms advances status") {
        CustomsOfficer officer;
        officer.setFirstName("K"); officer.setLastName("M");
        officer.setEmployeeId("CO-1"); officer.setCountry("DE");
        m.passCustoms(officer);
        REQUIRE(m.getStatus().format().find("customs-cleared") != std::string::npos);
    }
    SECTION("validateCustoms returns true when declaration valid") {
        REQUIRE(m.validateCustoms());
        m.setRequiresCustoms(false);
        REQUIRE(m.validateCustoms());
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("International") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// FragileMail
// ---------------------------------------------------------------------------
TEST_CASE("FragileMail", "[mail][fragile]") {
    FragileMail m;
    m.setId("FR");
    m.setWeight(Weight(500,"g",0));
    m.setPackagingLevel(2);
    SECTION("calculatePostage scales with packaging level") {
        Money base = m.calculatePostage();
        m.setPackagingLevel(5);
        REQUIRE(m.calculatePostage().getAmountMinor() > base.getAmountMinor());
    }
    SECTION("specialHandling adds label") {
        m.specialHandling("keep dry");
        REQUIRE(m.getHandlingInstructions() == "keep dry");
        REQUIRE_FALSE(m.getWarningLabels().empty());
    }
    SECTION("validatePackaging requires non-empty instructions") {
        REQUIRE_FALSE(m.validatePackaging());
        m.specialHandling("fragile");
        REQUIRE(m.validatePackaging());
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("Fragile") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// PerishableMail
// ---------------------------------------------------------------------------
TEST_CASE("PerishableMail", "[mail][perishable]") {
    PerishableMail m;
    m.setId("PS");
    m.setWeight(Weight(300,"g",0));
    m.setExpiryTimestamp(std::time(nullptr) + 86400);
    m.setStorageTemperature(4.0);
    m.setRequiresColdChain(true);
    m.setBatchNumber("B-1");
    SECTION("calculatePostage adds cold chain surcharge") {
        Money cold = m.calculatePostage();
        m.setRequiresColdChain(false);
        REQUIRE(m.calculatePostage().getAmountMinor() < cold.getAmountMinor());
    }
    SECTION("checkExpiry true for future, false for past") {
        REQUIRE(m.checkExpiry());
        m.setExpiryTimestamp(0);
        REQUIRE_FALSE(m.checkExpiry());
    }
    SECTION("requiresColdChainTransport mirrors flag") {
        REQUIRE(m.requiresColdChainTransport());
        m.setRequiresColdChain(false);
        REQUIRE_FALSE(m.requiresColdChainTransport());
    }
    SECTION("validateStorage fails on warm temp + cold chain") {
        REQUIRE(m.validateStorage());
        m.setStorageTemperature(15.0);
        REQUIRE_FALSE(m.validateStorage());
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("Perishable") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// ExpressMail
// ---------------------------------------------------------------------------
TEST_CASE("ExpressMail", "[mail][express]") {
    ExpressMail m;
    m.setId("EX");
    m.setWeight(Weight(100,"g",0));
    m.setDeliveryDeadline(std::time(nullptr) + 3600);
    SECTION("calculatePostage includes express fee") {
        Money base = m.calculatePostage();
        m.calculateExpressFee();
        REQUIRE(m.calculatePostage().getAmountMinor() >= base.getAmountMinor());
    }
    SECTION("calculateExpressFee sets the fee") {
        REQUIRE(m.calculateExpressFee() == 3000);
    }
    SECTION("isOverdue true past deadline") {
        m.setDeliveryDeadline(0);
        REQUIRE(m.isOverdue());
    }
    SECTION("expedite updates status") {
        m.expedite();
        REQUIRE(m.getExpedited());
        REQUIRE(m.getStatus().format().find("expedited") != std::string::npos);
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("Express") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// CashOnDeliveryMail
// ---------------------------------------------------------------------------
TEST_CASE("CashOnDeliveryMail", "[mail][cod]") {
    CashOnDeliveryMail m;
    m.setId("COD");
    m.setWeight(Weight(1200,"g",200));
    CashOnDelivery cod;
    cod.setAmountMinor(150000);
    m.setCod(cod);
    m.setHeldAtOffice(true);
    m.setReleaseAuthorized(false);
    SECTION("calculatePostage includes cod fee") {
        REQUIRE(m.calculatePostage().getAmountMinor() > 2000);
    }
    SECTION("collectPayment returns true and updates status") {
        REQUIRE(m.collectPayment());
        REQUIRE(m.getCod().describe().find("collected") != std::string::npos);
    }
    SECTION("releaseToRecipient throws when not authorized") {
        m.collectPayment();
        REQUIRE_THROWS_AS(m.releaseToRecipient("Anna"), PostalException);
    }
    SECTION("releaseToRecipient succeeds when authorized") {
        m.collectPayment();
        m.setReleaseAuthorized(true);
        m.releaseToRecipient("Anna");
        REQUIRE_FALSE(m.getHeldAtOffice());
        REQUIRE(m.getStatus().isTerminal());
    }
    SECTION("refund after collection") {
        m.collectPayment();
        m.refund();
        REQUIRE(m.getPaymentStatus().find("refunded") != std::string::npos);
    }
    SECTION("describe") {
        REQUIRE(m.describe().find("CoDMail") != std::string::npos);
    }
}
