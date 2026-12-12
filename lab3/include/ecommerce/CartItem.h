#ifndef ECOMMERCE_CARTITEM_H
#define ECOMMERCE_CARTITEM_H

#include <string>

namespace ecommerce {
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс CartItem
class CartItem {
public:
    CartItem() = default;
    virtual ~CartItem() = default;
    long long calculateSubtotal() const;
    void increaseQuantity(long long delta);
    void decreaseQuantity(long long delta);
    std::string describe() const;
    Product* getProduct() const { return product_; }
    void setProduct(Product* v) { product_ = v; }
    const long long& getQuantity() const { return quantity_; }
    long long& getQuantity() { return quantity_; }
    void setQuantity(const long long& v) { quantity_ = v; }
    const long long& getAddedAt() const { return addedAt_; }
    long long& getAddedAt() { return addedAt_; }
    void setAddedAt(const long long& v) { addedAt_ = v; }
    const bool& getGiftWrap() const { return giftWrap_; }
    bool& getGiftWrap() { return giftWrap_; }
    void setGiftWrap(const bool& v) { giftWrap_ = v; }
    const long long& getUnitPriceMinor() const { return unitPriceMinor_; }
    long long& getUnitPriceMinor() { return unitPriceMinor_; }
    void setUnitPriceMinor(const long long& v) { unitPriceMinor_ = v; }

protected:
    Product* product_ = nullptr; // товар
    long long quantity_ = 0; // количество
    long long addedAt_ = 0; // когда добавлен
    bool giftWrap_ = false; // подарочная упаковка
    long long unitPriceMinor_ = 0; // цена за единицу
};

} // namespace ecommerce

#endif // ECOMMERCE_CARTITEM_H
