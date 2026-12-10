#ifndef ECOMMERCE_CUSTOMER_H
#define ECOMMERCE_CUSTOMER_H

#include <string>
#include <vector>

namespace ecommerce {
    class Cart;
    class Product;
} // namespace ecommerce

#include "ecommerce/Address.h"
#include "ecommerce/Order.h"
#include "ecommerce/User.h"

namespace ecommerce {

// Класс Customer (наследник User)
class Customer : public User {
public:
    Customer() = default;
    virtual ~Customer() = default;
    Order* placeOrder(Cart* cart);
    void addToWishlist(Product* p);
    long long redeemPoints(long long qty);
    void earnPoints(long long amount);
    std::vector<Order*> viewOrders() const;
    const long long& getLoyaltyPoints() const { return loyaltyPoints_; }
    long long& getLoyaltyPoints() { return loyaltyPoints_; }
    void setLoyaltyPoints(const long long& v) { loyaltyPoints_ = v; }
    const Address& getDefaultShippingAddress() const { return defaultShippingAddress_; }
    Address& getDefaultShippingAddress() { return defaultShippingAddress_; }
    void setDefaultShippingAddress(const Address& v) { defaultShippingAddress_ = v; }
    const Address& getDefaultBillingAddress() const { return defaultBillingAddress_; }
    Address& getDefaultBillingAddress() { return defaultBillingAddress_; }
    void setDefaultBillingAddress(const Address& v) { defaultBillingAddress_ = v; }
    const std::vector<Product*>& getWishlist() const { return wishlist_; }
    std::vector<Product*>& getWishlist() { return wishlist_; }
    void setWishlist(const std::vector<Product*>& v) { wishlist_ = v; }
    const std::vector<Order*>& getOrderHistory() const { return orderHistory_; }
    std::vector<Order*>& getOrderHistory() { return orderHistory_; }
    void setOrderHistory(const std::vector<Order*>& v) { orderHistory_ = v; }

protected:
    long long loyaltyPoints_ = 0; // бонусные баллы
    Address defaultShippingAddress_; // адрес доставки по умолчанию
    Address defaultBillingAddress_; // адрес оплаты по умолчанию
    std::vector<Product*> wishlist_; // список желаний
    std::vector<Order*> orderHistory_; // история заказов
};

} // namespace ecommerce

#endif // ECOMMERCE_CUSTOMER_H
