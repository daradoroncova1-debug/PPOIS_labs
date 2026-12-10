#ifndef ECOMMERCE_ORDERITEM_H
#define ECOMMERCE_ORDERITEM_H

#include <string>

namespace ecommerce {
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс OrderItem
class OrderItem {
public:
    OrderItem() = default;
    virtual ~OrderItem() = default;
    void calculateTotal();
    std::string describe() const;
    Product* getProduct() const { return product_; }
    void setProduct(Product* v) { product_ = v; }
    const long long& getQuantity() const { return quantity_; }
    long long& getQuantity() { return quantity_; }
    void setQuantity(const long long& v) { quantity_ = v; }
    const long long& getUnitPriceMinor() const { return unitPriceMinor_; }
    long long& getUnitPriceMinor() { return unitPriceMinor_; }
    void setUnitPriceMinor(const long long& v) { unitPriceMinor_ = v; }
    const long long& getLineTotalMinor() const { return lineTotalMinor_; }
    long long& getLineTotalMinor() { return lineTotalMinor_; }
    void setLineTotalMinor(const long long& v) { lineTotalMinor_ = v; }
    const bool& getGiftWrap() const { return giftWrap_; }
    bool& getGiftWrap() { return giftWrap_; }
    void setGiftWrap(const bool& v) { giftWrap_ = v; }

protected:
    Product* product_ = nullptr; // товар
    long long quantity_ = 0; // количество
    long long unitPriceMinor_ = 0; // цена за единицу
    long long lineTotalMinor_ = 0; // итог по строке
    bool giftWrap_ = false; // подарочная упаковка
};

} // namespace ecommerce

#endif // ECOMMERCE_ORDERITEM_H
