#include "ecommerce/CustomMadeProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money CustomMadeProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long prod = productionTimeDays_ * 100; return Money(base + prod, price_.getCurrencyCode(), price_.getPrecision());
}

long long CustomMadeProduct::collectDeposit() {
    if (!depositRequired_) return 0; if (depositAmountMinor_ <= 0) throw ECommerceException("bad deposit"); return depositAmountMinor_;
}

void CustomMadeProduct::startProduction() {
    if (productionStarted_) throw ECommerceException("already started"); productionStarted_ = true;
}

std::string CustomMadeProduct::describe() const {
    return "Custom[" + name_ + "," + std::to_string(productionTimeDays_) + "d]";
}

bool CustomMadeProduct::validate() const {
    if (productionTimeDays_ <= 0) return false; return Product::validate();
}

} // namespace ecommerce
