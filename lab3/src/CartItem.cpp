#include "ecommerce/CartItem.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long CartItem::calculateSubtotal() const {
    if (product_ == nullptr) throw ProductNotFoundException("null product"); long long wrap = giftWrap_ ? 500 : 0; return unitPriceMinor_ * quantity_ + wrap;
}

void CartItem::increaseQuantity(long long delta) {
    if (delta <= 0) throw ECommerceException("bad delta"); quantity_ += delta;
}

void CartItem::decreaseQuantity(long long delta) {
    if (delta <= 0) throw ECommerceException("bad delta"); if (delta > quantity_) throw ECommerceException("delta > quantity"); quantity_ -= delta;
}

std::string CartItem::describe() const {
    return (product_ ? product_->getName() : "null") + " x" + std::to_string(quantity_) + " = " + std::to_string(calculateSubtotal());
}

} // namespace ecommerce
