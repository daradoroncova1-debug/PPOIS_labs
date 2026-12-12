#ifndef ECOMMERCE_STOCKITEM_H
#define ECOMMERCE_STOCKITEM_H

#include <string>

namespace ecommerce {
    class Product;
    class StorageLocation;
} // namespace ecommerce


namespace ecommerce {

// Класс StockItem
class StockItem {
public:
    StockItem() = default;
    virtual ~StockItem() = default;
    void reserve(long long qty);
    void release(long long qty);
    void sell(long long qty);
    std::string describe() const;
    Product* getProduct() const { return product_; }
    void setProduct(Product* v) { product_ = v; }
    const long long& getQuantity() const { return quantity_; }
    long long& getQuantity() { return quantity_; }
    void setQuantity(const long long& v) { quantity_ = v; }
    StorageLocation* getLocation() const { return location_; }
    void setLocation(StorageLocation* v) { location_ = v; }
    const long long& getLastRestocked() const { return lastRestocked_; }
    long long& getLastRestocked() { return lastRestocked_; }
    void setLastRestocked(const long long& v) { lastRestocked_ = v; }
    const long long& getReserved() const { return reserved_; }
    long long& getReserved() { return reserved_; }
    void setReserved(const long long& v) { reserved_ = v; }

protected:
    Product* product_ = nullptr; // товар
    long long quantity_ = 0; // количество
    StorageLocation* location_ = nullptr; // место хранения
    long long lastRestocked_ = 0; // последнее пополнение
    long long reserved_ = 0; // зарезервировано
};

} // namespace ecommerce

#endif // ECOMMERCE_STOCKITEM_H
