#include "ecommerce/Product.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money Product::applyDiscount(int percent) {
    if (percent < 0 || percent > 100) throw ECommerceException("bad discount"); long long base = price_.getAmountMinor(); long long disc = base * percent / 100; return Money(base - disc, price_.getCurrencyCode(), price_.getPrecision());
}

long long Product::updateStock(long long delta) {
    if (inStock_ + delta < 0) throw OutOfStockException("insufficient stock"); inStock_ += delta; return inStock_;
}

std::string Product::getAvailability() const {
    if (inStock_ == 0) return "out-of-stock"; if (inStock_ < 5) return "low-stock"; return "in-stock";
}

std::string Product::describe() const {
    return id_ + " " + name_ + " (" + price_.format() + ")";
}

bool Product::validate() const {
    return !id_.empty() && !name_.empty() && price_.isPositive();
}

} // namespace ecommerce
