#include "ecommerce/StockItem.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void StockItem::reserve(long long qty) {
    if (qty <= 0) throw ECommerceException("bad qty"); if (qty > quantity_ - reserved_) throw OutOfStockException("insufficient stock"); reserved_ += qty;
}

void StockItem::release(long long qty) {
    if (qty <= 0 || qty > reserved_) throw ECommerceException("bad qty"); reserved_ -= qty;
}

void StockItem::sell(long long qty) {
    if (qty <= 0) throw ECommerceException("bad qty"); if (qty > quantity_ - reserved_) throw OutOfStockException("insufficient stock"); quantity_ -= qty;
}

std::string StockItem::describe() const {
    return (product_ ? product_->getName() : "null") + " qty=" + std::to_string(quantity_) + " res=" + std::to_string(reserved_);
}

} // namespace ecommerce
