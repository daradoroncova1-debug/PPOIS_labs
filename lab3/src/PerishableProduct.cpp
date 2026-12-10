#include "ecommerce/PerishableProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money PerishableProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long cold = requiresColdChain_ ? 2000 : 0; return Money(base + cold, price_.getCurrencyCode(), price_.getPrecision());
}

bool PerishableProduct::checkFreshness() const {
    return expiryTimestamp_ > std::time(nullptr);
}

bool PerishableProduct::requiresColdChainTransport() const {
    return requiresColdChain_;
}

std::string PerishableProduct::describe() const {
    return "Perishable[" + name_ + ",batch=" + batchNumber_ + "]";
}

bool PerishableProduct::validate() const {
    if (expiryTimestamp_ <= 0) return false; return Product::validate();
}

} // namespace ecommerce
