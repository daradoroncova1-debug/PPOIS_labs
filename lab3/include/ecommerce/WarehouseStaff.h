#ifndef ECOMMERCE_WAREHOUSESTAFF_H
#define ECOMMERCE_WAREHOUSESTAFF_H

#include <string>

namespace ecommerce {
    class Order;
} // namespace ecommerce

#include "ecommerce/User.h"

namespace ecommerce {

// Класс WarehouseStaff (наследник User)
class WarehouseStaff : public User {
public:
    WarehouseStaff() = default;
    virtual ~WarehouseStaff() = default;
    void pickOrder(Order* o);
    void packOrder(Order* o);
    void markShipped(Order* o);
    void restockItem(const std::string& productId, long long qty);
    const std::string& getWarehouseId() const { return warehouseId_; }
    std::string& getWarehouseId() { return warehouseId_; }
    void setWarehouseId(const std::string& v) { warehouseId_ = v; }
    const long long& getShiftStart() const { return shiftStart_; }
    long long& getShiftStart() { return shiftStart_; }
    void setShiftStart(const long long& v) { shiftStart_ = v; }
    const long long& getItemsProcessed() const { return itemsProcessed_; }
    long long& getItemsProcessed() { return itemsProcessed_; }
    void setItemsProcessed(const long long& v) { itemsProcessed_ = v; }

protected:
    std::string warehouseId_; // ид склада
    long long shiftStart_ = 0; // начало смены
    long long itemsProcessed_ = 0; // обработано товаров
};

} // namespace ecommerce

#endif // ECOMMERCE_WAREHOUSESTAFF_H
