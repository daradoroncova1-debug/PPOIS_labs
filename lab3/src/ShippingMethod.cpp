#include "ecommerce/ShippingMethod.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long ShippingMethod::calculateRate(long long weight) const {
    return baseRateMinor_ + weight / 100;
}

} // namespace ecommerce
