#include "ecommerce/Coupon.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Coupon::redeem() {
    if (!isValid()) throw InvalidCouponException("coupon invalid"); if (usedCount_ >= usageLimit_) throw InvalidCouponException("usage limit reached"); usedCount_++;
}

bool Coupon::isValid() const {
    return active_ && (expiresAt_ == 0 || expiresAt_ > std::time(nullptr)) && usedCount_ < usageLimit_ && discount_ != nullptr;
}

std::string Coupon::describe() const {
    return code_ + " [" + std::to_string(usedCount_) + "/" + std::to_string(usageLimit_) + "]";
}

} // namespace ecommerce
