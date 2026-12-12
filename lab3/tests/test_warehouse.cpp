// Модульные тесты для Warehouse, Inventory, StockItem, StorageLocation, Supplier.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Address makeAddr() {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode("220001", "BY", "NNNNNN"),
                   GPSPosition(53.9, 27.56, 5.0, 0));
}

static PhysicalProduct* makeProduct(const std::string& id = "P1") {
    auto* p = new PhysicalProduct();
    p->setId(id);
    p->setName("Keyboard");
    p->setPrice(Money(5000, "USD", 2));
    p->setInStock(10);
    p->setWeightGrams(800);
    return p;
}

static StockItem* makeStockItem(long long qty = 10) {
    auto* si = new StockItem();
    si->setProduct(makeProduct());
    si->setQuantity(qty);
    si->setReserved(0);
    return si;
}

static Inventory* makeInventoryWithItem(long long qty = 10) {
    auto* inv = new Inventory();
    inv->setWarehouseId("WH-1");
    inv->addItem(makeStockItem(qty));
    return inv;
}

// ---------------------------------------------------------------------------
// StockItem
// ---------------------------------------------------------------------------
TEST_CASE("StockItem behaviours", "[warehouse][stockitem]") {
    SECTION("reserve decreases available capacity") {
        auto* si = makeStockItem(10);
        si->reserve(3);
        REQUIRE(si->getReserved() == 3);
        delete si;
    }
    SECTION("reserve throws on non-positive qty") {
        auto* si = makeStockItem(10);
        REQUIRE_THROWS_AS(si->reserve(0), ECommerceException);
        REQUIRE_THROWS_AS(si->reserve(-1), ECommerceException);
        delete si;
    }
    SECTION("reserve throws when over available") {
        auto* si = makeStockItem(10);
        REQUIRE_THROWS_AS(si->reserve(11), OutOfStockException);
        delete si;
    }
    SECTION("release decreases reserved count") {
        auto* si = makeStockItem(10);
        si->reserve(5);
        si->release(2);
        REQUIRE(si->getReserved() == 3);
        delete si;
    }
    SECTION("release throws on non-positive qty") {
        auto* si = makeStockItem(10);
        REQUIRE_THROWS_AS(si->release(0), ECommerceException);
        delete si;
    }
    SECTION("release throws when qty exceeds reserved") {
        auto* si = makeStockItem(10);
        si->reserve(2);
        REQUIRE_THROWS_AS(si->release(5), ECommerceException);
        delete si;
    }
    SECTION("sell decreases quantity") {
        auto* si = makeStockItem(10);
        si->sell(3);
        REQUIRE(si->getQuantity() == 7);
        delete si;
    }
    SECTION("sell throws on non-positive qty") {
        auto* si = makeStockItem(10);
        REQUIRE_THROWS_AS(si->sell(0), ECommerceException);
        delete si;
    }
    SECTION("sell throws when not enough available") {
        auto* si = makeStockItem(10);
        si->reserve(8);
        REQUIRE_THROWS_AS(si->sell(5), OutOfStockException); // only 2 available
        delete si;
    }
    SECTION("describe mentions product name, qty and reserved") {
        auto* si = makeStockItem(10);
        si->reserve(2);
        std::string s = si->describe();
        REQUIRE(s.find("Keyboard") != std::string::npos);
        REQUIRE(s.find("qty=10") != std::string::npos);
        REQUIRE(s.find("res=2") != std::string::npos);
        delete si;
    }
}

// ---------------------------------------------------------------------------
// StorageLocation
// ---------------------------------------------------------------------------
TEST_CASE("StorageLocation behaviours", "[warehouse][storagelocation]") {
    SECTION("assign marks location occupied") {
        StorageLocation sl;
        sl.setCode("A-1-2");
        sl.setAisle("A"); sl.setShelf("1"); sl.setBin("2");
        sl.assign(makeProduct());
        REQUIRE(sl.getOccupied());
    }
    SECTION("assign throws on null product") {
        StorageLocation sl;
        REQUIRE_THROWS_AS(sl.assign(nullptr), ProductNotFoundException);
    }
    SECTION("assign throws when already occupied") {
        StorageLocation sl;
        sl.assign(makeProduct());
        REQUIRE_THROWS_AS(sl.assign(makeProduct()), ECommerceException);
    }
    SECTION("release clears occupied flag") {
        StorageLocation sl;
        sl.assign(makeProduct());
        REQUIRE(sl.getOccupied());
        sl.release();
        REQUIRE_FALSE(sl.getOccupied());
    }
    SECTION("describe mentions code, aisle, shelf and bin") {
        StorageLocation sl;
        sl.setCode("LOC-1");
        sl.setAisle("A"); sl.setShelf("1"); sl.setBin("2");
        std::string s = sl.describe();
        REQUIRE(s.find("LOC-1") != std::string::npos);
        REQUIRE(s.find("A-1-2") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Inventory
// ---------------------------------------------------------------------------
TEST_CASE("Inventory behaviours", "[warehouse][inventory]") {
    SECTION("addItem appends and increments counters") {
        Inventory inv;
        inv.addItem(makeStockItem(5));
        REQUIRE(inv.getItems().size() == 1);
        REQUIRE(inv.getTotalItems() == 1);
        REQUIRE(inv.getLastUpdated() > 0);
    }
    SECTION("addItem throws on null") {
        Inventory inv;
        REQUIRE_THROWS_AS(inv.addItem(nullptr), ECommerceException);
    }
    SECTION("removeItem removes by product id") {
        Inventory inv;
        inv.addItem(makeStockItem(5));
        inv.removeItem("P1");
        REQUIRE(inv.getItems().empty());
        REQUIRE(inv.getTotalItems() == 0);
    }
    SECTION("removeItem throws when not in inventory") {
        Inventory inv;
        REQUIRE_THROWS_AS(inv.removeItem("missing"), ProductNotFoundException);
    }
    SECTION("checkAvailability returns quantity minus reserved") {
        auto* inv = makeInventoryWithItem(10);
        inv->getItems()[0]->setReserved(3);
        REQUIRE(inv->checkAvailability("P1") == 7);
        delete inv;
    }
    SECTION("checkAvailability returns 0 for missing product") {
        Inventory inv;
        REQUIRE(inv.checkAvailability("missing") == 0);
    }
    SECTION("restock increases quantity for existing product") {
        auto* inv = makeInventoryWithItem(10);
        long long before = inv->getItems()[0]->getQuantity();
        inv->restock("P1", 5);
        REQUIRE(inv->getItems()[0]->getQuantity() == before + 5);
        delete inv;
    }
    SECTION("restock throws on empty product id") {
        auto* inv = makeInventoryWithItem(10);
        REQUIRE_THROWS_AS(inv->restock("", 5), ProductNotFoundException);
        delete inv;
    }
    SECTION("restock throws on non-positive qty") {
        auto* inv = makeInventoryWithItem(10);
        REQUIRE_THROWS_AS(inv->restock("P1", 0), ECommerceException);
        delete inv;
    }
    SECTION("restock throws when product not in inventory") {
        auto* inv = makeInventoryWithItem(10);
        REQUIRE_THROWS_AS(inv->restock("missing", 5), ProductNotFoundException);
        delete inv;
    }
    SECTION("describe mentions warehouse id and item count") {
        auto* inv = makeInventoryWithItem(5);
        std::string s = inv->describe();
        REQUIRE(s.find("WH-1") != std::string::npos);
        REQUIRE(s.find("items=1") != std::string::npos);
        delete inv;
    }
}

// ---------------------------------------------------------------------------
// Warehouse
// ---------------------------------------------------------------------------
TEST_CASE("Warehouse behaviours", "[warehouse][warehouse]") {
    SECTION("receiveStock delegates to inventory") {
        Warehouse wh;
        wh.setId("WH-1");
        wh.setAddress(makeAddr());
        wh.setCapacity(1000);
        wh.setInventory(makeInventoryWithItem(10));
        wh.receiveStock("P1", 5);
        REQUIRE(wh.checkStock("P1") == 15);
    }
    SECTION("receiveStock throws when no inventory set") {
        Warehouse wh;
        REQUIRE_THROWS_AS(wh.receiveStock("P1", 5), ECommerceException);
    }
    SECTION("shipOut succeeds when enough stock") {
        Warehouse wh;
        wh.setId("WH-1");
        auto* inv = makeInventoryWithItem(10);
        wh.setInventory(inv);
        wh.shipOut("P1", 5); // no throw
        REQUIRE(wh.checkStock("P1") == 10);
    }
    SECTION("shipOut throws when out of stock") {
        Warehouse wh;
        wh.setId("WH-1");
        wh.setInventory(makeInventoryWithItem(5));
        REQUIRE_THROWS_AS(wh.shipOut("P1", 10), OutOfStockException);
    }
    SECTION("shipOut throws when no inventory set") {
        Warehouse wh;
        REQUIRE_THROWS_AS(wh.shipOut("P1", 1), ECommerceException);
    }
    SECTION("checkStock returns 0 when no inventory") {
        Warehouse wh;
        REQUIRE(wh.checkStock("P1") == 0);
    }
    SECTION("checkStock returns availability when inventory present") {
        Warehouse wh;
        wh.setInventory(makeInventoryWithItem(7));
        REQUIRE(wh.checkStock("P1") == 7);
    }
    SECTION("describe mentions id and capacity") {
        Warehouse wh;
        wh.setId("WH-1");
        wh.setCapacity(5000);
        std::string s = wh.describe();
        REQUIRE(s.find("WH-1") != std::string::npos);
        REQUIRE(s.find("cap=5000") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Supplier
// ---------------------------------------------------------------------------
TEST_CASE("Supplier behaviours", "[warehouse][supplier]") {
    SECTION("placeOrder returns order id with product and qty") {
        Supplier s;
        s.setId("SUP-1");
        s.setName("Acme");
        std::string id = s.placeOrder("P1", 5);
        REQUIRE(id.find("PO-P1-5") != std::string::npos);
    }
    SECTION("placeOrder throws on empty product id") {
        Supplier s;
        REQUIRE_THROWS_AS(s.placeOrder("", 5), ProductNotFoundException);
    }
    SECTION("placeOrder throws on non-positive qty") {
        Supplier s;
        REQUIRE_THROWS_AS(s.placeOrder("P1", 0), ECommerceException);
        REQUIRE_THROWS_AS(s.placeOrder("P1", -1), ECommerceException);
    }
    SECTION("trackOrder returns string with lead time") {
        Supplier s;
        s.setLeadTimeDays(7);
        std::string r = s.trackOrder("PO-1");
        REQUIRE(r.find("7") != std::string::npos);
    }
    SECTION("trackOrder throws on empty order id") {
        Supplier s;
        REQUIRE_THROWS_AS(s.trackOrder(""), ECommerceException);
    }
    SECTION("describe mentions name, id and lead time") {
        Supplier s;
        s.setId("SUP-1");
        s.setName("Acme");
        s.setLeadTimeDays(14);
        std::string d = s.describe();
        REQUIRE(d.find("Acme") != std::string::npos);
        REQUIRE(d.find("SUP-1") != std::string::npos);
        REQUIRE(d.find("lead=14d") != std::string::npos);
    }
}
