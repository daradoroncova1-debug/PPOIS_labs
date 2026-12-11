#include "ecommerce/SubscriptionProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money SubscriptionProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long cycle = billingCycleDays_ * 50; return Money(base + cycle, price_.getCurrencyCode(), price_.getPrecision());
}

bool SubscriptionProduct::startTrial(const std::string& customerId) {
    if (customerId.empty()) throw InvalidCredentialsException("empty customer"); if (trialPeriodDays_ <= 0) throw ECommerceException("no trial"); activeSubscribers_++; return true;
}

void SubscriptionProduct::cancel(const std::string& customerId) {
    if (customerId.empty()) throw InvalidCredentialsException("empty customer"); if (activeSubscribers_ <= 0) throw ECommerceException("no subscribers"); activeSubscribers_--;
}

bool SubscriptionProduct::renew(const std::string& customerId) {
    if (customerId.empty()) throw InvalidCredentialsException("empty customer"); if (!autoRenew_) return false; return true;
}

std::string SubscriptionProduct::describe() const {
    return "Subscription[" + name_ + "," + std::to_string(billingCycleDays_) + "d] " + price_.format();
}

} // namespace ecommerce
