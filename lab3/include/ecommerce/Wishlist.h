#ifndef ECOMMERCE_WISHLIST_H
#define ECOMMERCE_WISHLIST_H

#include <algorithm>
#include <string>
#include <vector>

namespace ecommerce {
    class Cart;
    class Customer;
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс Wishlist
class Wishlist {
public:
    Wishlist() = default;
    virtual ~Wishlist() = default;
    void addItem(Product* p);
    void removeItem(const std::string& productId);
    void moveToCart(const std::string& productId, Cart* cart);
    std::string share();
    std::string describe() const;
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::vector<Product*>& getItems() const { return items_; }
    std::vector<Product*>& getItems() { return items_; }
    void setItems(const std::vector<Product*>& v) { items_ = v; }
    const long long& getCreatedAt() const { return createdAt_; }
    long long& getCreatedAt() { return createdAt_; }
    void setCreatedAt(const long long& v) { createdAt_ = v; }
    const bool& getShared() const { return shared_; }
    bool& getShared() { return shared_; }
    void setShared(const bool& v) { shared_ = v; }

protected:
    Customer* customer_ = nullptr; // владелец
    std::vector<Product*> items_; // товары
    long long createdAt_ = 0; // создан
    bool shared_ = false; // расшарен
};

} // namespace ecommerce

#endif // ECOMMERCE_WISHLIST_H
