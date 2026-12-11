#include "ecommerce/OrderItem.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void OrderItem::calculateTotal() {
    if (product_ == nullptr) throw ProductNotFoundException("null product"); long long wrap = giftWrap_ ? 500 : 0; lineTotalMinor_ = unitPriceMinor_ * quantity_ + wrap;
}

std::string OrderItem::describe() const {
    return (product_ ? product_->getName() : "null") + " x" + std::to_string(quantity_) + " = " + std::to_string(lineTotalMinor_);
}

} // namespace ecommerce
