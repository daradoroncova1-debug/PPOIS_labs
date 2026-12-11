#include "ecommerce/Quantity.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Quantity Quantity::add(const Quantity& other) {
    if (unit_ != other.unit_) throw ECommerceException("unit mismatch"); return Quantity(amount_ + other.amount_, unit_);
}

Quantity Quantity::subtract(const Quantity& other) const {
    if (unit_ != other.unit_) throw ECommerceException("unit mismatch"); if (other.amount_ > amount_) throw OutOfStockException("negative quantity"); return Quantity(amount_ - other.amount_, unit_);
}

long long Quantity::toInt() const {
    return amount_;
}

bool Quantity::isZero() const {
    return amount_ == 0;
}

std::string Quantity::format() const {
    return std::to_string(amount_) + " " + unit_;
}

} // namespace ecommerce
