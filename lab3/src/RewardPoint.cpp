#include "ecommerce/RewardPoint.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool RewardPoint::isExpired() const {
    return expiresAt_ > 0 && expiresAt_ < std::time(nullptr);
}

long long RewardPoint::redeem() {
    if (redeemed_) throw ECommerceException("already redeemed"); if (isExpired()) throw ECommerceException("expired"); redeemed_ = true; return amount_;
}

std::string RewardPoint::describe() const {
    return std::to_string(amount_) + " pts [" + source_ + "]";
}

} // namespace ecommerce
