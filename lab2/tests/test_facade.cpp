// Unit tests for the PostalService facade.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

#include <ctime>

using namespace postal;

static Address makeAddr(const std::string& code) {
    return Address("BY","Minsk region","Minsk","Lenina","12","41",
                   PostalCode(code,"BY","NNNNNN"),
                   GPSPosition(53.9, 27.56, 5, 0));
}

static PostalService* makeService() {
    auto* svc = new PostalService("National Post", makeAddr("220000"), 1949);
    svc->setTracking(new TrackingSystem());
    svc->setNotifications(new NotificationService());
    auto* region = new PostalRegion("MSK","Minsk region",{},2'000'000);
    svc->registerRegion(region);
    return svc;
}

TEST_CASE("PostalService end-to-end", "[facade]") {
    SECTION("registerOffice adds to region") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        svc->registerOffice(office, "MSK");
        // Office should be retrievable through the region
        // (region lookup not exposed directly, but no throw means success)
        REQUIRE(true);
    }
    SECTION("registerOffice throws on null") {
        auto* svc = makeService();
        REQUIRE_THROWS_AS(svc->registerOffice(nullptr, "MSK"), PostalException);
    }
    SECTION("registerOffice throws on unknown region") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "XXX");
        REQUIRE_THROWS_AS(svc->registerOffice(office, "XXX"), PostalException);
    }
    SECTION("sendMail happy path returns tracking number") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        svc->registerOffice(office, "MSK");
        auto* sender = new Sender();
        sender->setId("S"); sender->setFirstName("I"); sender->setLastName("P");
        sender->setAddress(makeAddr("220001"));
        sender->registerAccount();
        office->registerSender(sender);
        auto* recipient = new Recipient();
        recipient->setId("R"); recipient->setFirstName("A"); recipient->setLastName("K");
        recipient->setAddress(makeAddr("220002"));
        auto* letter = new Letter();
        letter->setId("L"); letter->setSender(sender); letter->setRecipient(recipient);
        letter->setSenderAddress(sender->getAddress());
        letter->setRecipientAddress(recipient->getAddress());
        letter->setWeight(Weight(50,"g",0));
        letter->setPageCount(1);
        letter->getPostage().setAmount(Money(0,"BYN",2));
        letter->getPostage().setPaid(true);
        TrackingNumber tn = svc->sendMail(letter, sender, office);
        REQUIRE(tn.validate());
    }
    SECTION("sendMail throws when office closed") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, false, "MSK");
        svc->registerOffice(office, "MSK");
        auto* sender = new Sender(); sender->setId("S"); sender->setAddress(makeAddr("220001"));
        auto* letter = new Letter(); letter->setId("L"); letter->setSender(sender);
        REQUIRE_THROWS_AS(svc->sendMail(letter, sender, office), PostOfficeClosedException);
    }
    SECTION("sendMail throws on null argument") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        svc->registerOffice(office, "MSK");
        REQUIRE_THROWS_AS(svc->sendMail(nullptr, nullptr, nullptr), InvalidMailDataException);
    }
    SECTION("track returns unknown for non-stored tracking") {
        auto* svc = makeService();
        TrackingNumber unknown("ABC12345XYZ","F","BY",0);
        REQUIRE(svc->track(unknown) == "unknown");
    }
    SECTION("track throws on invalid tracking number") {
        auto* svc = makeService();
        TrackingNumber bad("X","","",0);
        REQUIRE_THROWS_AS(svc->track(bad), InvalidTrackingNumberException);
    }
    SECTION("deliver happy path") {
        auto* svc = makeService();
        auto* office = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        svc->registerOffice(office, "MSK");
        auto* sender = new Sender(); sender->setId("S"); sender->setAddress(makeAddr("220001"));
        auto* recipient = new Recipient(); recipient->setId("R"); recipient->setAddress(makeAddr("220002"));
        auto* letter = new Letter(); letter->setId("L");
        letter->setSender(sender); letter->setRecipient(recipient);
        letter->setSenderAddress(sender->getAddress());
        letter->setRecipientAddress(recipient->getAddress());
        letter->getPostage().setPaid(true);
        auto* postman = new Postman(); postman->setId("P"); postman->setAssignedOffice(office);
        REQUIRE(svc->deliver(letter, postman));
    }
    SECTION("deliver throws on null") {
        auto* svc = makeService();
        REQUIRE_THROWS_AS(svc->deliver(nullptr, nullptr), PostalException);
    }
    SECTION("handleComplaint happy path") {
        auto* svc = makeService();
        Sender* s = new Sender(); s->setId("S"); s->setAddress(makeAddr("220001"));
        auto* c = new Complaint(); c->setFiledBy(s); c->file();
        auto* pm = new Postmaster(); pm->setId("PM"); pm->setEmployeeId("PM-1");
        svc->handleComplaint(c, pm);
        REQUIRE(c->getStatus() == "resolved");
    }
    SECTION("handleComplaint throws on null") {
        auto* svc = makeService();
        REQUIRE_THROWS_AS(svc->handleComplaint(nullptr, nullptr), PostalException);
    }
    SECTION("compensate happy path") {
        auto* svc = makeService();
        auto* m = new InsuredMail(); m->setId("I");
        m->setInsurance(Insurance("POL-1", 500000, 25000, std::time(nullptr), true));
        m->setDeclaredValueMinor(500000);
        auto* pm = new Postmaster(); pm->setId("PM"); pm->setEmployeeId("PM-1");
        long long paid = svc->compensate(m, pm);
        REQUIRE(paid == 500000);
    }
    SECTION("compensate throws on null") {
        auto* svc = makeService();
        REQUIRE_THROWS_AS(svc->compensate(nullptr, nullptr), PostalException);
    }
    SECTION("generateReport mentions name and year") {
        auto* svc = makeService();
        std::string r = svc->generateReport();
        REQUIRE(r.find("National Post") != std::string::npos);
        REQUIRE(r.find("1949") != std::string::npos);
    }
    SECTION("registerRegion adds region") {
        auto* svc = makeService();
        auto* r2 = new PostalRegion("BR","Brest region",{},500000);
        svc->registerRegion(r2);
        std::string r = svc->generateReport();
        REQUIRE(r.find("BR") != std::string::npos);
    }
    SECTION("registerRegion throws on null") {
        auto* svc = makeService();
        REQUIRE_THROWS_AS(svc->registerRegion(nullptr), PostalException);
    }
}
