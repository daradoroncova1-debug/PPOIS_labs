#include "ecommerce/StandardShipping.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long StandardShipping::calculateRate(long long weight) const {
    if (weight > maxWeightGrams_) throw ShippingUnavailableException("exceeds max weight"); return baseRateMinor_ + weight / 100;
}

std::string StandardShipping::describe() const {
    return "Standard[" + zone_ + "," + std::to_string(estimatedDays_) + "d]";
}

} // namespace ecommerce
