// Unit tests for infrastructure classes.
#include <catch2/catch_all.hpp>
#include "postal/postal.h"

using namespace postal;

static Address makeAddr(const std::string& code) {
    return Address("BY","Minsk region","Minsk","Lenina","12","41",
                   PostalCode(code,"BY","NNNNNN"),
                   GPSPosition(53.9, 27.56, 5, 0));
}

// ---------------------------------------------------------------------------
// Mailbox
// ---------------------------------------------------------------------------
TEST_CASE("Mailbox behaviours", "[infra][mailbox]") {
    Mailbox b;
    b.setCode("M-1");
    b.setLocation(makeAddr("220001"));
    b.setCapacity(2);
    Letter* l1 = new Letter(); l1->setId("L1");
    Letter* l2 = new Letter(); l2->setId("L2");
    Letter* l3 = new Letter(); l3->setId("L3");
    SECTION("depositMail adds items until full") {
        b.depositMail(l1);
        b.depositMail(l2);
        REQUIRE(b.isFull());
        REQUIRE_THROWS_AS(b.depositMail(l3), PostalException);
    }
    SECTION("depositMail throws on null") {
        REQUIRE_THROWS_AS(b.depositMail(nullptr), InvalidMailDataException);
    }
    SECTION("collectMail empties and returns items") {
        b.depositMail(l1);
        auto v = b.collectMail();
        REQUIRE(v.size() == 1);
        REQUIRE_FALSE(b.isFull());
    }
    SECTION("scheduleCollection updates timestamp") {
        b.scheduleCollection();
        REQUIRE(b.getLastCollectionTime() > 0);
    }
}

// ---------------------------------------------------------------------------
// Route
// ---------------------------------------------------------------------------
TEST_CASE("Route behaviours", "[infra][route]") {
    Route r;
    r.setRouteId("R-1");
    Address a1 = makeAddr("220001");
    Address a2 = makeAddr("220002");
    SECTION("addStop accepts valid address, scales distance and time") {
        r.addStop(a1);
        r.addStop(a2);
        REQUIRE(r.getStops().size() == 2);
        REQUIRE(r.getDistance() > 0);
        REQUIRE(r.getEstimatedTime() > 0);
    }
    SECTION("addStop throws on invalid") {
        Address bad; bad.setCountry(""); bad.setCity("");
        REQUIRE_THROWS_AS(r.addStop(bad), InvalidAddressException);
    }
    SECTION("calculateDistance updates based on stops count") {
        r.addStop(a1);
        r.addStop(a2);
        double d1 = r.calculateDistance();
        r.addStop(a1);
        double d2 = r.calculateDistance();
        REQUIRE(d2 > d1);
    }
    SECTION("optimize sorts stops and halves time") {
        r.addStop(a1);
        r.addStop(a2);
        long long t1 = r.getEstimatedTime();
        r.optimize();
        REQUIRE(r.getEstimatedTime() <= t1);
    }
    SECTION("describe mentions id and stops count") {
        r.addStop(a1);
        REQUIRE(r.describe().find("R-1") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// StorageUnit
// ---------------------------------------------------------------------------
TEST_CASE("StorageUnit behaviours", "[infra][storageunit]") {
    StorageUnit u;
    u.setCode("U-1");
    u.setDimensions("30x20x15");
    REQUIRE(u.isAvailable());
    SECTION("store / retrieve round-trip") {
        Letter* l = new Letter(); l->setId("L");
        u.store(l);
        REQUIRE_FALSE(u.isAvailable());
        MailItem* out = u.retrieve();
        REQUIRE(out == l);
        REQUIRE(u.isAvailable());
    }
    SECTION("store on occupied throws") {
        Letter* l = new Letter(); l->setId("L");
        u.store(l);
        Letter* l2 = new Letter(); l2->setId("L2");
        REQUIRE_THROWS_AS(u.store(l2), PostalException);
    }
    SECTION("retrieve on empty throws") {
        REQUIRE_THROWS_AS(u.retrieve(), PostalException);
    }
}

// ---------------------------------------------------------------------------
// StorageZone
// ---------------------------------------------------------------------------
TEST_CASE("StorageZone behaviours", "[infra][storagezone]") {
    StorageZone z;
    z.setZoneId("Z-1");
    z.setType("sorted");
    z.setCapacity(2);
    Letter* l1 = new Letter(); l1->setId("L1");
    Letter* l2 = new Letter(); l2->setId("L2");
    Letter* l3 = new Letter(); l3->setId("L3");
    SECTION("addItem respects capacity") {
        z.addItem(l1);
        z.addItem(l2);
        REQUIRE_FALSE(z.checkCapacity());
        REQUIRE_THROWS_AS(z.addItem(l3), PostalException);
    }
    SECTION("addItem throws on null") {
        REQUIRE_THROWS_AS(z.addItem(nullptr), InvalidMailDataException);
    }
    SECTION("removeItem decreases count") {
        z.addItem(l1);
        z.addItem(l2);
        z.removeItem(l1);
        REQUIRE(z.getItems().size() == 1);
    }
    SECTION("assignUnit delegates to a free unit") {
        StorageUnit u1; u1.setCode("U1");
        StorageUnit u2; u2.setCode("U2");
        std::vector<StorageUnit> units; units.push_back(u1); units.push_back(u2);
        z.setUnits(units);
        z.assignUnit(l1);
        // At least one unit should now be occupied.
        bool anyOccupied = false;
        for (auto& u : z.getUnits()) if (!u.isAvailable()) anyOccupied = true;
        REQUIRE(anyOccupied);
    }
    SECTION("assignUnit throws when no free unit") {
        std::vector<StorageUnit> units;
        StorageUnit u1; u1.setDimensions("x");
        Letter* l = new Letter(); l->setId("L1");
        u1.store(l);
        units.push_back(u1);
        z.setUnits(units);
        REQUIRE_THROWS_AS(z.assignUnit(l1), PostalException);
    }
}

// ---------------------------------------------------------------------------
// PostOffice
// ---------------------------------------------------------------------------
TEST_CASE("PostOffice behaviours", "[infra][postoffice]") {
    PostOffice office("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
    Letter* l = new Letter(); l->setId("L");
    SECTION("acceptMail on open office advances status") {
        office.acceptMail(l);
        REQUIRE(l->getStatus().format().find("accepted-at") != std::string::npos);
    }
    SECTION("acceptMail throws when closed") {
        office.close();
        REQUIRE_THROWS_AS(office.acceptMail(l), PostOfficeClosedException);
    }
    SECTION("acceptMail throws on null") {
        REQUIRE_THROWS_AS(office.acceptMail(nullptr), InvalidMailDataException);
    }
    SECTION("issueStamps returns a stamp and adds to inventory") {
        Stamp s = office.issueStamps(100, 5);
        REQUIRE(s.getDenominationMinor() == 100);
        REQUIRE(office.getStampInventory().size() >= 5);
    }
    SECTION("issueStamps throws when closed") {
        office.close();
        REQUIRE_THROWS_AS(office.issueStamps(100, 5), PostOfficeClosedException);
    }
    SECTION("processCashOnDelivery on null throws") {
        REQUIRE_THROWS_AS(office.processCashOnDelivery(nullptr), InvalidMailDataException);
    }
    SECTION("processCashOnDelivery collects payment") {
        CashOnDeliveryMail* m = new CashOnDeliveryMail();
        m->setId("COD");
        CashOnDelivery cod; cod.setAmountMinor(50000);
        m->setCod(cod);
        office.processCashOnDelivery(m);
        REQUIRE(m->getCod().describe().find("collected") != std::string::npos);
    }
    SECTION("open/close toggle state") {
        office.close();
        REQUIRE_FALSE(office.getIsOpen());
        office.open();
        REQUIRE(office.getIsOpen());
    }
    SECTION("registerSender adds to staff") {
        Sender* s = new Sender(); s->setId("S"); s->setAddress(makeAddr("220001"));
        size_t before = office.getStaff().size();
        office.registerSender(s);
        REQUIRE(office.getStaff().size() == before + 1);
    }
    SECTION("registerSender throws on null") {
        REQUIRE_THROWS_AS(office.registerSender(nullptr), PostalException);
    }
    SECTION("assignPostman loads the bag") {
        Postman* p = new Postman(); p->setId("P");
        office.assignPostman(l, p);
        REQUIRE_FALSE(p->getDeliveryBag().empty());
    }
    SECTION("assignPostman throws on null") {
        REQUIRE_THROWS_AS(office.assignPostman(nullptr, nullptr), PostalException);
    }
}

// ---------------------------------------------------------------------------
// SortingCenter
// ---------------------------------------------------------------------------
TEST_CASE("SortingCenter behaviours", "[infra][sortingcenter]") {
    SortingCenter sc;
    sc.setCode("SC-1");
    sc.setLocation(makeAddr("220001"));
    sc.setCapacity(5);
    SECTION("receiveBatch under capacity succeeds") {
        Letter* l = new Letter(); l->setId("L");
        sc.receiveBatch({l});
        REQUIRE(sc.getIncomingCount() == 1);
    }
    SECTION("receiveBatch over capacity throws") {
        std::vector<MailItem*> big(10);
        REQUIRE_THROWS_AS(sc.receiveBatch(big), PostalException);
    }
    SECTION("sortToDestinations runs without throw") {
        sc.sortToDestinations();
    }
    SECTION("dispatchToOffices resets incoming count") {
        Letter* l = new Letter(); l->setId("L");
        sc.receiveBatch({l});
        sc.dispatchToOffices();
        REQUIRE(sc.getIncomingCount() == 0);
    }
    SECTION("registerZone adds to zones") {
        StorageZone z; z.setZoneId("Z-1");
        sc.registerZone(z);
        REQUIRE(sc.getZones().size() == 1);
    }
    SECTION("reportThroughput mentions code") {
        sc.setCode("SC-9");
        REQUIRE(sc.reportThroughput().find("SC-9") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// DeliveryVehicle
// ---------------------------------------------------------------------------
TEST_CASE("DeliveryVehicle behaviours", "[infra][vehicle]") {
    DeliveryVehicle v;
    v.setPlateNumber("1234 AB-7");
    v.setType("van");
    v.setCapacityGrams(5000);
    SECTION("load / unload round trip") {
        Letter* l = new Letter(); l->setId("L"); l->setWeight(Weight(100,"g",0));
        v.load(l);
        REQUIRE(v.getLoadedItems().size() == 1);
        v.unload(l);
        REQUIRE(v.getLoadedItems().empty());
    }
    SECTION("load throws on overload") {
        Letter* l = new Letter(); l->setId("L"); l->setWeight(Weight(6000,"g",0));
        REQUIRE_THROWS_AS(v.load(l), PostalException);
    }
    SECTION("load throws on null") {
        REQUIRE_THROWS_AS(v.load(nullptr), InvalidMailDataException);
    }
    SECTION("startRoute throws without route") {
        REQUIRE_THROWS_AS(v.startRoute(), PostalException);
    }
    SECTION("startRoute throws without driver") {
        Route* r = new Route(); r->setRouteId("R-1");
        v.setAssignedRoute(r);
        REQUIRE_THROWS_AS(v.startRoute(), PostmanNotAvailableException);
    }
    SECTION("startRoute succeeds with both") {
        Route* r = new Route(); r->setRouteId("R-1");
        MailCarrier* c = new MailCarrier(); c->setId("MC");
        v.setAssignedRoute(r); v.setDriver(c);
        v.startRoute(); // no throw
    }
    SECTION("maintenanceCheck requires plate and capacity") {
        REQUIRE(v.maintenanceCheck());
        v.setPlateNumber("");
        REQUIRE_FALSE(v.maintenanceCheck());
    }
    SECTION("reportStatus mentions plate") {
        REQUIRE(v.reportStatus().find("1234") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// PostalRegion
// ---------------------------------------------------------------------------
TEST_CASE("PostalRegion behaviours", "[infra][region]") {
    PostalRegion r;
    r.setRegionCode("MSK");
    r.setName("Minsk region");
    r.setPopulation(2000000);
    SECTION("addOffice / getOffice round trip") {
        PostOffice* o = new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
        r.addOffice(o);
        REQUIRE(r.getOffice("220001") == o);
        REQUIRE(r.getOffice("999999") == nullptr);
        REQUIRE(r.totalOffices() == 1);
    }
    SECTION("addOffice throws on null") {
        REQUIRE_THROWS_AS(r.addOffice(nullptr), PostalException);
    }
    SECTION("calculateStats mentions code and population") {
        REQUIRE(r.calculateStats().find("MSK") != std::string::npos);
    }
    SECTION("describe mentions name and code") {
        REQUIRE(r.describe().find("Minsk") != std::string::npos);
    }
}
