// Unit tests for Person hierarchy, Customer, Complaint.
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
// Person (abstract) — tested through Sender
// ---------------------------------------------------------------------------
TEST_CASE("Person via Sender: identify and updateAddress", "[people][person]") {
    Sender s;
    s.setId("S-1"); s.setFirstName("Ivan"); s.setLastName("Petrov");
    s.setAddress(makeAddr("220001"));
    s.setPhone("+375291234567");
    REQUIRE(s.identify() == "S-1:Ivan Petrov");
    REQUIRE(s.getFullName() == "Ivan Petrov");
    SECTION("updateAddress accepts valid") {
        s.updateAddress(makeAddr("220002"));
        REQUIRE(s.getAddress().getCity() == "Minsk");
    }
    SECTION("updateAddress rejects invalid") {
        Address bad; bad.setCountry(""); bad.setCity("");
        REQUIRE_THROWS_AS(s.updateAddress(bad), InvalidAddressException);
    }
    SECTION("contact with phone succeeds") {
        s.contact("hello");
    }
    SECTION("contact without phone throws") {
        s.setPhone("");
        REQUIRE_THROWS_AS(s.contact("x"), PostalException);
    }
}

// ---------------------------------------------------------------------------
// Sender
// ---------------------------------------------------------------------------
TEST_CASE("Sender behaviours", "[people][sender]") {
    Sender s;
    s.setId("S"); s.setFirstName("I"); s.setLastName("P");
    s.setAddress(makeAddr("220001"));
    s.registerAccount();
    REQUIRE_FALSE(s.getAccountNumber().empty());

    Letter* l = new Letter();
    l->setId("L"); l->setSender(&s);
    l->setWeight(Weight(50,"g",0));
    SECTION("sendMail adds to sentItems") {
        s.sendMail(l);
        REQUIRE(s.getSentItems().size() == 1);
    }
    SECTION("trackMail finds known tracking") {
        l->assignTrackingNumber(TrackingNumber::generate("BY"));
        s.sendMail(l);
        REQUIRE_FALSE(s.trackMail(l->getTrackingNumber()).empty());
    }
    SECTION("trackMail throws on unknown tracking") {
        s.sendMail(l);
        REQUIRE_THROWS_AS(s.trackMail(TrackingNumber("XYZ","F","BY",0)), InvalidTrackingNumberException);
    }
    SECTION("requestReturn calls returnToSender") {
        s.sendMail(l);
        s.requestReturn(l);
        REQUIRE(l->getStatus().isTerminal());
    }
    SECTION("payPostage throws on non-positive amount") {
        REQUIRE_THROWS_AS(s.payPostage(0), PostalException);
        REQUIRE_THROWS_AS(s.payPostage(-1), PostalException);
    }
    SECTION("payPostage decreases balance") {
        s.payPostage(100);
        REQUIRE(s.getCreditBalanceMinor() == -100);
    }
    SECTION("registerAccount sets account number") {
        s.registerAccount();
        REQUIRE_FALSE(s.getAccountNumber().empty());
        REQUIRE(s.getRegisteredAt() > 0);
    }
    SECTION("sendMail throws on null") {
        REQUIRE_THROWS_AS(s.sendMail(nullptr), InvalidMailDataException);
    }
}

// ---------------------------------------------------------------------------
// Recipient
// ---------------------------------------------------------------------------
TEST_CASE("Recipient behaviours", "[people][recipient]") {
    Recipient r;
    r.setId("R"); r.setFirstName("A"); r.setLastName("K");
    r.setAddress(makeAddr("220002"));

    Letter* l = new Letter();
    l->setId("L");
    SECTION("receiveMail adds to receivedItems") {
        r.receiveMail(l);
        REQUIRE(r.getReceivedItems().size() == 1);
    }
    SECTION("signFor updates status") {
        r.receiveMail(l);
        r.signFor(l);
        REQUIRE(l->getStatus().format().find("signed") != std::string::npos);
    }
    SECTION("refuse triggers return to sender") {
        r.receiveMail(l);
        r.refuse(l);
        REQUIRE(l->getStatus().isTerminal());
    }
    SECTION("notify throws on null sender") {
        REQUIRE_THROWS_AS(r.notify(nullptr), PostalException);
    }
    SECTION("listReceived returns the vector") {
        r.receiveMail(l);
        REQUIRE_FALSE(r.listReceived().empty());
    }
    SECTION("receiveMail throws on null") {
        REQUIRE_THROWS_AS(r.receiveMail(nullptr), InvalidMailDataException);
    }
}

// ---------------------------------------------------------------------------
// Postman
// ---------------------------------------------------------------------------
TEST_CASE("Postman behaviours", "[people][postman]") {
    Postman p;
    p.setId("P"); p.setFirstName("P"); p.setLastName("S");
    p.setEmployeeId("EMP-100");

    Letter* l = new Letter();
    l->setId("L");
    Sender* s = new Sender(); s->setId("S"); s->setAddress(makeAddr("220001"));
    Recipient* r = new Recipient(); r->setId("R"); r->setAddress(makeAddr("220002"));
    l->setSender(s); l->setRecipient(r);
    l->setSenderAddress(s->getAddress());
    l->setRecipientAddress(r->getAddress());
    l->getPostage().setPaid(true);

    SECTION("loadBag stores items") {
        p.loadBag({l});
        REQUIRE_FALSE(p.getDeliveryBag().empty());
    }
    SECTION("deliver succeeds when deliverable") {
        REQUIRE(p.deliver(l));
    }
    SECTION("deliver throws on null") {
        REQUIRE_THROWS_AS(p.deliver(nullptr), InvalidMailDataException);
    }
    SECTION("deliver throws when not deliverable") {
        l->getPostage().setPaid(false);
        REQUIRE_THROWS_AS(p.deliver(l), MailNotDeliveredException);
    }
    SECTION("markUndeliverable updates status") {
        p.markUndeliverable(l, "no such address");
        REQUIRE(l->getStatus().format().find("undeliverable") != std::string::npos);
    }
    SECTION("collectFromMailbox returns deposited items") {
        Mailbox box;
        box.setCode("M-1");
        box.setLocation(makeAddr("220001"));
        box.setCapacity(10);
        box.depositMail(l);
        auto v = p.collectFromMailbox(box);
        REQUIRE(v.size() == 1);
    }
    SECTION("returnToOffice clears bag") {
        p.loadBag({l});
        p.returnToOffice();
        REQUIRE(p.getDeliveryBag().empty());
    }
    SECTION("signOff throws when bag non-empty") {
        p.loadBag({l});
        REQUIRE_THROWS_AS(p.signOff(), PostalException);
        p.returnToOffice();
        p.signOff();
    }
}

// ---------------------------------------------------------------------------
// Sorter
// ---------------------------------------------------------------------------
TEST_CASE("Sorter behaviours", "[people][sorter]") {
    Sorter s;
    s.setId("SO"); s.setEmployeeId("EMP-1");
    s.startShift();
    REQUIRE(s.getProcessedCount() == 0);
    Letter* l = new Letter();
    l->setId("L");
    SECTION("sortMail increments count and status") {
        s.sortMail(l);
        REQUIRE(s.getProcessedCount() == 1);
        REQUIRE(l->getStatus().format().find("sorted") != std::string::npos);
    }
    SECTION("sortMail throws on null") {
        REQUIRE_THROWS_AS(s.sortMail(nullptr), InvalidMailDataException);
    }
    SECTION("scanItem does not throw on valid") {
        s.scanItem(l);
    }
    SECTION("scanItem throws on null") {
        REQUIRE_THROWS_AS(s.scanItem(nullptr), InvalidMailDataException);
    }
    SECTION("assignBin updates status") {
        s.assignBin(l);
        REQUIRE(l->getStatus().format().find("binned") != std::string::npos);
    }
    SECTION("reportDailyCount matches processed") {
        s.sortMail(l); s.sortMail(l);
        REQUIRE(s.reportDailyCount() == 2);
    }
}

// ---------------------------------------------------------------------------
// Postmaster
// ---------------------------------------------------------------------------
TEST_CASE("Postmaster behaviours", "[people][postmaster]") {
    Postmaster pm;
    pm.setId("PM"); pm.setEmployeeId("PM-1");
    pm.setAuthorizationLevel(4);

    SECTION("authorizeInsured succeeds when level >= 3") {
        InsuredMail* m = new InsuredMail();
        m->setId("I");
        pm.authorizeInsured(m);
        REQUIRE(m->getClaimEligible());
    }
    SECTION("authorizeInsured throws when level < 3") {
        pm.setAuthorizationLevel(2);
        InsuredMail* m = new InsuredMail();
        REQUIRE_THROWS_AS(pm.authorizeInsured(m), PostalException);
    }
    SECTION("authorizeInsured throws on null") {
        REQUIRE_THROWS_AS(pm.authorizeInsured(nullptr), InvalidMailDataException);
    }
    SECTION("resolveComplaint") {
        Complaint* c = new Complaint();
        Sender* s = new Sender(); s->setId("S");
        c->setFiledBy(s);
        c->file();
        pm.resolveComplaint(c);
        REQUIRE(c->describe().find("resolved") != std::string::npos);
    }
    SECTION("resolveComplaint throws on null") {
        REQUIRE_THROWS_AS(pm.resolveComplaint(nullptr), InvalidMailDataException);
    }
    SECTION("approveCompensation pays out and counts") {
        Insurance ins("P", 100000, 0, 0, true);
        long long paid = pm.approveCompensation(ins, 50000);
        REQUIRE(paid == 50000);
        REQUIRE(pm.getDecisions() == 1);
    }
    SECTION("reviewDailyReport") {
        pm.reviewDailyReport();
    }
    SECTION("assignPostman loads the bag") {
        Letter* l = new Letter(); l->setId("L");
        Postman* p = new Postman(); p->setId("P");
        pm.assignPostman(l, p);
        REQUIRE_FALSE(p->getDeliveryBag().empty());
    }
    SECTION("closeOffice with managedOffice set") {
        PostOffice* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        pm.setManagedOffice(office);
        pm.closeOffice();
        REQUIRE_FALSE(office->getIsOpen());
    }
    SECTION("assignPostman throws on null") {
        REQUIRE_THROWS_AS(pm.assignPostman(nullptr, nullptr), PostalException);
    }
}

// ---------------------------------------------------------------------------
// CustomsOfficer
// ---------------------------------------------------------------------------
TEST_CASE("CustomsOfficer behaviours", "[people][customs]") {
    CustomsOfficer co;
    co.setId("CO"); co.setEmployeeId("CO-1"); co.setCountry("DE");
    SECTION("clearCustoms succeeds with valid declaration") {
        CustomsDeclaration cd;
        cd.setOriginCountry("BY"); cd.setDestinationCountry("DE");
        cd.declare("books", 1000);
        co.clearCustoms(&cd);
        REQUIRE(co.getClearanceCount() == 1);
    }
    SECTION("clearCustoms throws on invalid declaration") {
        CustomsDeclaration cd;
        REQUIRE_THROWS_AS(co.clearCustoms(&cd), CustomsHeldException);
    }
    SECTION("clearCustoms throws on null") {
        REQUIRE_THROWS_AS(co.clearCustoms(nullptr), InvalidMailDataException);
    }
    SECTION("inspect returns validation result") {
        InternationalMail m;
        m.setRequiresCustoms(true);
        CustomsDeclaration cd;
        cd.setOriginCountry("BY"); cd.setDestinationCountry("DE");
        cd.declare("books", 1000);
        m.setCustoms(cd);
        REQUIRE(co.inspect(&m));
    }
    SECTION("inspect throws on null") {
        REQUIRE_THROWS_AS(co.inspect(nullptr), InvalidMailDataException);
    }
    SECTION("rejectItem advances status") {
        InternationalMail* m = new InternationalMail();
        m->setId("X");
        co.rejectItem(m, "prohibited");
        REQUIRE(m->getStatus().format().find("customs-rejected") != std::string::npos);
        REQUIRE(co.getRejectedCount() == 1);
    }
    SECTION("applyTariff delegates to declaration") {
        CustomsDeclaration cd;
        cd.setOriginCountry("BY"); cd.setDestinationCountry("DE");
        cd.declare("books", 100000);
        REQUIRE(co.applyTariff(&cd, 0.1) == 10000);
    }
    SECTION("applyTariff throws on null") {
        REQUIRE_THROWS_AS(co.applyTariff(nullptr, 0.1), InvalidMailDataException);
    }
    SECTION("logInspection") {
        REQUIRE_FALSE(co.logInspection().empty());
    }
}

// ---------------------------------------------------------------------------
// MailCarrier
// ---------------------------------------------------------------------------
TEST_CASE("MailCarrier behaviours", "[people][carrier]") {
    MailCarrier mc;
    mc.setId("MC"); mc.setEmployeeId("MC-1"); mc.setLicenseNumber("L-1");

    SECTION("load throws without vehicle") {
        std::vector<MailItem*> v;
        REQUIRE_THROWS_AS(mc.load(v), PostalException);
    }
    SECTION("driveRoute throws on null") {
        REQUIRE_THROWS_AS(mc.driveRoute(nullptr), PostalException);
    }
    SECTION("driveRoute with route increments hours") {
        Route* r = new Route();
        r->setRouteId("R-1");
        r->setEstimatedTime(3600);
        mc.setHoursWorked(0);
        mc.driveRoute(r);
        REQUIRE(mc.getHoursWorked() == 1);
    }
    SECTION("unload is safe without vehicle") {
        mc.unload(); // does not throw
    }
    SECTION("rest resets hours") {
        mc.setHoursWorked(10);
        mc.rest();
        REQUIRE(mc.getHoursWorked() == 0);
    }
    SECTION("reportDelay is callable") {
        mc.reportDelay("traffic");
    }
}

// ---------------------------------------------------------------------------
// Customer
// ---------------------------------------------------------------------------
TEST_CASE("Customer behaviours", "[audit][customer]") {
    Customer c;
    c.setRegisteredAddress(makeAddr("220001"));
    SECTION("registerCustomer sets id") {
        c.registerCustomer();
        REQUIRE_FALSE(c.getCustomerId().empty());
    }
    SECTION("updateProfile throws on null sender") {
        REQUIRE_THROWS_AS(c.updateProfile(nullptr), PostalException);
    }
    SECTION("updateProfile sets sender profile") {
        Sender* s = new Sender(); s->setId("S");
        c.updateProfile(s);
        REQUIRE(c.getSenderProfile() == s);
    }
    SECTION("earnPoints accumulates from amount") {
        c.earnPoints(500);
        REQUIRE(c.getLoyaltyPoints() == 5);
    }
    SECTION("redeemPoints decreases balance") {
        c.earnPoints(1000);
        REQUIRE(c.redeemPoints(5) == 5);
        REQUIRE(c.getLoyaltyPoints() == 5);
    }
    SECTION("redeemPoints throws when insufficient") {
        REQUIRE_THROWS_AS(c.redeemPoints(10), PostalException);
    }
    SECTION("describe mentions customer id") {
        c.setCustomerId("C-1");
        REQUIRE(c.describe().find("C-1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Complaint
// ---------------------------------------------------------------------------
TEST_CASE("Complaint behaviours", "[audit][complaint]") {
    Complaint c;
    c.setDescription("late delivery");
    SECTION("file throws without sender") {
        REQUIRE_THROWS_AS(c.file(), PostalException);
    }
    SECTION("file assigns id and status") {
        Sender* s = new Sender(); s->setId("S");
        c.setFiledBy(s);
        c.file();
        REQUIRE_FALSE(c.getComplaintId().empty());
        REQUIRE(c.getStatus() == "filed");
    }
    SECTION("resolve after file") {
        Sender* s = new Sender(); s->setId("S");
        c.setFiledBy(s);
        c.file();
        c.resolve();
        REQUIRE(c.getStatus() == "resolved");
    }
    SECTION("resolve twice throws") {
        Sender* s = new Sender(); s->setId("S");
        c.setFiledBy(s);
        c.file();
        c.resolve();
        REQUIRE_THROWS_AS(c.resolve(), PostalException);
    }
    SECTION("escalate after file") {
        Sender* s = new Sender(); s->setId("S");
        c.setFiledBy(s);
        c.file();
        c.escalate();
        REQUIRE(c.getStatus() == "escalated");
    }
    SECTION("escalate without file throws") {
        REQUIRE_THROWS_AS(c.escalate(), PostalException);
    }
    SECTION("assignTo throws on null postmaster") {
        REQUIRE_THROWS_AS(c.assignTo(nullptr), PostalException);
    }
    SECTION("assignTo sets status with postmaster id") {
        Sender* s = new Sender(); s->setId("S");
        c.setFiledBy(s);
        c.file();
        Postmaster* pm = new Postmaster(); pm->setEmployeeId("PM-1");
        c.assignTo(pm);
        REQUIRE(c.getStatus().find("assigned") != std::string::npos);
    }
    SECTION("describe mentions description and status") {
        c.setComplaintId("CMP-1"); c.setStatus("filed");
        REQUIRE(c.describe().find("late delivery") != std::string::npos);
        REQUIRE(c.describe().find("filed") != std::string::npos);
    }
}
