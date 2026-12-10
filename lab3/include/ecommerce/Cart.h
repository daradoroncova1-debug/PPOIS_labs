#ifndef ECOMMERCE_CART_H
#define ECOMMERCE_CART_H

#include <algorithm>
#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class CartItem;
    class Coupon;
    class Customer;
    class Product;
} // namespace ecommerce

#include "ecommerce/Order.h"

namespace ecommerce {

// Класс Cart
class Cart {
public:
    Cart() = default;
    virtual ~Cart() = default;
    void addItem(Product* p, long long qty);
    void removeItem(const std::string& productId);
    void clear();
    bool applyCoupon(Coupon* c);
    long long calculateTotal() const;
    Order* checkout();
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::vector<CartItem*>& getItems() const { return items_; }
    std::vector<CartItem*>& getItems() { return items_; }
    void setItems(const std::vector<CartItem*>& v) { items_ = v; }
    const std::string& getCouponCode() const { return couponCode_; }
    std::string& getCouponCode() { return couponCode_; }
    void setCouponCode(const std::string& v) { couponCode_ = v; }
    const long long& getSubtotalMinor() const { return subtotalMinor_; }
    long long& getSubtotalMinor() { return subtotalMinor_; }
    void setSubtotalMinor(const long long& v) { subtotalMinor_ = v; }
    const long long& getDiscountAppliedMinor() const { return discountAppliedMinor_; }
    long long& getDiscountAppliedMinor() { return discountAppliedMinor_; }
    void setDiscountAppliedMinor(const long long& v) { discountAppliedMinor_ = v; }
    const std::string& getCurrency() const { return currency_; }
    std::string& getCurrency() { return currency_; }
    void setCurrency(const std::string& v) { currency_ = v; }

protected:
    Customer* customer_ = nullptr; // владелец корзины
    std::vector<CartItem*> items_; // позиции
    std::string couponCode_; // применённый купон
    long long subtotalMinor_ = 0; // подытог
    long long discountAppliedMinor_ = 0; // скидка
    std::string currency_; // валюта
};

} // namespace ecommerce

#endif // ECOMMERCE_CART_H
