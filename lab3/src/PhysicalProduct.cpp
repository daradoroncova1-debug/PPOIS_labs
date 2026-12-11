#include "ecommerce/PhysicalProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money PhysicalProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long assembly = requiresAssembly_ ? 5000 : 0; long long weight = weightGrams_ / 100; return Money(base + assembly + weight, price_.getCurrencyCode(), price_.getPrecision());
}

long long PhysicalProduct::calculateShipping(const std::string& zone) const {
    if (zone.empty()) throw ShippingUnavailableException("empty zone"); long long base = 1000; if (zone == "international") base = 5000; return base + weightGrams_ / 100;
}

bool PhysicalProduct::requiresSpecialHandling() const {
    return shippingClass_ == "hazardous" || shippingClass_ == "oversized";
}

std::string PhysicalProduct::describe() const {
    return "Physical[" + name_ + "," + std::to_string(weightGrams_) + "g] " + price_.format();
}

bool PhysicalProduct::validate() const {
    if (weightGrams_ <= 0) return false; return Product::validate();
}

} // namespace ecommerce
