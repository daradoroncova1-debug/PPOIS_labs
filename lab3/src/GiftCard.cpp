#include "ecommerce/GiftCard.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money GiftCard::calculateFinalPrice() {
    return Money(amountMinor_, price_.getCurrencyCode(), price_.getPrecision());
}

bool GiftCard::redeem(const std::string& code) {
    if (code != redemptionCode_) throw InvalidCouponException("bad redemption code"); if (redeemed_) throw ECommerceException("already redeemed"); redeemed_ = true; return true;
}

long long GiftCard::checkBalance() const {
    return redeemed_ ? 0 : amountMinor_;
}

std::string GiftCard::describe() const {
    return "GiftCard[" + std::to_string(amountMinor_) + "," + (redeemed_ ? "redeemed" : "active") + "]";
}

} // namespace ecommerce
