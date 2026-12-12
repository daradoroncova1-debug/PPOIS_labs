#include "ecommerce/PercentageDiscount.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long PercentageDiscount::apply(long long amount) const {
    if (percent_ < 0 || percent_ > 100) throw InvalidCouponException("bad percent"); long long disc = amount * percent_ / 100; if (maxAmountMinor_ > 0 && disc > maxAmountMinor_) disc = maxAmountMinor_; return amount - disc;
}

std::string PercentageDiscount::describe() const {
    return "PercentageDiscount[" + std::to_string(percent_) + "%]";
}

} // namespace ecommerce
