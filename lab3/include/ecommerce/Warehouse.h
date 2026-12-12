#ifndef ECOMMERCE_WAREHOUSE_H
#define ECOMMERCE_WAREHOUSE_H

#include <string>

namespace ecommerce {
    class Inventory;
    class WarehouseStaff;
} // namespace ecommerce

#include "ecommerce/Address.h"

namespace ecommerce {

// Класс Warehouse
class Warehouse {
public:
    Warehouse() = default;
    virtual ~Warehouse() = default;
    void receiveStock(const std::string& productId, long long qty);
    void shipOut(const std::string& productId, long long qty);
    long long checkStock(const std::string& productId) const;
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const Address& getAddress() const { return address_; }
    Address& getAddress() { return address_; }
    void setAddress(const Address& v) { address_ = v; }
    const long long& getCapacity() const { return capacity_; }
    long long& getCapacity() { return capacity_; }
    void setCapacity(const long long& v) { capacity_ = v; }
    Inventory* getInventory() const { return inventory_; }
    void setInventory(Inventory* v) { inventory_ = v; }
    WarehouseStaff* getManager() const { return manager_; }
    void setManager(WarehouseStaff* v) { manager_ = v; }

protected:
    std::string id_; // идентификатор
    Address address_; // адрес
    long long capacity_ = 0; // вместимость
    Inventory* inventory_ = nullptr; // запасы
    WarehouseStaff* manager_ = nullptr; // заведующий
};

} // namespace ecommerce

#endif // ECOMMERCE_WAREHOUSE_H
