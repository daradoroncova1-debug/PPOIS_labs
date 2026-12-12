#ifndef ECOMMERCE_INVENTORY_H
#define ECOMMERCE_INVENTORY_H

#include <algorithm>
#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class StockItem;
} // namespace ecommerce


namespace ecommerce {

// Класс Inventory
class Inventory {
public:
    Inventory() = default;
    virtual ~Inventory() = default;
    void addItem(StockItem* it);
    void removeItem(const std::string& productId);
    long long checkAvailability(const std::string& productId) const;
    void restock(const std::string& productId, long long qty);
    std::string describe() const;
    const std::string& getWarehouseId() const { return warehouseId_; }
    std::string& getWarehouseId() { return warehouseId_; }
    void setWarehouseId(const std::string& v) { warehouseId_ = v; }
    const std::vector<StockItem*>& getItems() const { return items_; }
    std::vector<StockItem*>& getItems() { return items_; }
    void setItems(const std::vector<StockItem*>& v) { items_ = v; }
    const long long& getLastUpdated() const { return lastUpdated_; }
    long long& getLastUpdated() { return lastUpdated_; }
    void setLastUpdated(const long long& v) { lastUpdated_ = v; }
    const long long& getTotalItems() const { return totalItems_; }
    long long& getTotalItems() { return totalItems_; }
    void setTotalItems(const long long& v) { totalItems_ = v; }

protected:
    std::string warehouseId_; // ид склада
    std::vector<StockItem*> items_; // запасы
    long long lastUpdated_ = 0; // последнее обновление
    long long totalItems_ = 0; // всего позиций
};

} // namespace ecommerce

#endif // ECOMMERCE_INVENTORY_H
