#include "ecommerce/FragileProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money FragileProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long ins = calculateInsurance(); return Money(base + ins, price_.getCurrencyCode(), price_.getPrecision());
}

long long FragileProduct::calculateInsurance() const {
    if (!insuranceRequired_) return 0; return insuranceAmountMinor_ / 10;
}

bool FragileProduct::validatePackaging() const {
    return packagingLevel_ >= 3 && !handlingInstructions_.empty();
}

std::string FragileProduct::describe() const {
    return "Fragile[" + name_ + ",pack=" + std::to_string(packagingLevel_) + "]";
}

} // namespace ecommerce
