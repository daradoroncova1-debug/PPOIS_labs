#include "ecommerce/Discount.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long Discount::apply(long long amount) const {
    if (amount < 0) throw ECommerceException("bad amount"); if (!isValid()) throw InvalidCouponException("discount expired"); return amount;
}

bool Discount::isValid() const {
    return validUntil_ == 0 || validUntil_ > std::time(nullptr);
}

} // namespace ecommerce
