#include "ecommerce/Customer.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Order* Customer::placeOrder(Cart* cart) {
    if (cart == nullptr) throw ECommerceException("null cart"); Order* o = cart->checkout(); orderHistory_.push_back(o); return o;
}

void Customer::addToWishlist(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); wishlist_.push_back(p);
}

long long Customer::redeemPoints(long long qty) {
    if (qty <= 0) throw ECommerceException("bad qty"); if (qty > loyaltyPoints_) throw InsufficientFundsException("not enough points"); loyaltyPoints_ -= qty; return qty;
}

void Customer::earnPoints(long long amount) {
    if (amount < 0) throw ECommerceException("negative amount"); loyaltyPoints_ += amount / 100;
}

std::vector<Order*> Customer::viewOrders() const {
    return orderHistory_;
}

} // namespace ecommerce
