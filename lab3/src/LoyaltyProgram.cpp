#include "ecommerce/LoyaltyProgram.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void LoyaltyProgram::earnPoints(long long amount) {
    if (amount < 0) throw ECommerceException("negative amount"); points_ += amount / 100; totalSpentMinor_ += amount;
}

long long LoyaltyProgram::redeemPoints(long long qty) {
    if (qty <= 0) throw ECommerceException("bad qty"); if (qty > points_) throw InsufficientFundsException("not enough points"); points_ -= qty; return qty;
}

std::string LoyaltyProgram::checkTierUpgrade() {
    if (totalSpentMinor_ > 1000000) tier_ = "platinum"; else if (totalSpentMinor_ > 500000) tier_ = "gold"; else if (totalSpentMinor_ > 100000) tier_ = "silver"; else tier_ = "bronze"; return tier_;
}

std::string LoyaltyProgram::describe() const {
    return "Loyalty[" + tier_ + ",pts=" + std::to_string(points_) + "]";
}

} // namespace ecommerce
