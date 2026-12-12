#include "ecommerce/Cart.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Cart::addItem(Product* p, long long qty) {
    if (p == nullptr) throw ProductNotFoundException("null product"); if (qty <= 0) throw ECommerceException("bad qty"); if (p->getInStock() < qty) throw OutOfStockException("insufficient stock"); auto* it = new CartItem(); it->setProduct(p); it->setQuantity(qty); it->setUnitPriceMinor(p->getPrice().getAmountMinor()); it->setAddedAt(std::time(nullptr)); items_.push_back(it); subtotalMinor_ += it->calculateSubtotal();
}

void Cart::removeItem(const std::string& productId) {
    auto it = std::find_if(items_.begin(), items_.end(), [&](CartItem* ci){ return ci && ci->getProduct() && ci->getProduct()->getId() == productId; }); if (it == items_.end()) throw ProductNotFoundException("not in cart"); subtotalMinor_ -= (*it)->calculateSubtotal(); items_.erase(it);
}

void Cart::clear() {
    items_.clear(); subtotalMinor_ = 0; discountAppliedMinor_ = 0; couponCode_.clear();
}

bool Cart::applyCoupon(Coupon* c) {
    if (c == nullptr) throw InvalidCouponException("null coupon"); if (!c->isValid()) throw InvalidCouponException("coupon invalid"); c->redeem(); discountAppliedMinor_ = subtotalMinor_ - c->getDiscount()->apply(subtotalMinor_); couponCode_ = c->getCode(); return true;
}

long long Cart::calculateTotal() const {
    if (items_.empty()) throw CartEmptyException("cart is empty"); return subtotalMinor_ - discountAppliedMinor_;
}

Order* Cart::checkout() {
    if (items_.empty()) throw CartEmptyException("cannot checkout empty cart"); auto* o = new Order(); o->setId("ORD" + std::to_string(std::time(nullptr))); o->setCustomer(customer_); o->setStatus("confirmed"); o->setTotalAmount(Money(calculateTotal(), currency_, 2)); return o;
}

} // namespace ecommerce
