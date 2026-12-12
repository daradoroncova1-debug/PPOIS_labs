#include "ecommerce/FixedDiscount.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long FixedDiscount::apply(long long amount) const {
    if (amount < minOrderMinor_) throw InvalidCouponException("order below minimum"); if (amountMinor_ > amount) return 0; return amount - amountMinor_;
}

std::string FixedDiscount::describe() const {
    return "FixedDiscount[" + std::to_string(amountMinor_) + "]";
}

} // namespace ecommerce
