#include "postal/Insurance.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

long long Insurance::calculatePremium(int coveragePercent) {
    if (coveragePercent < 0 || coveragePercent > 100) throw InsuranceExceededException("bad coverage"); premiumMinor_ = coverageAmountMinor_ * coveragePercent / 100; return premiumMinor_;
}

long long Insurance::fileClaim(const std::string& reason, long long amount) {
    if (!valid_) throw PostalException("policy invalid"); if (amount > coverageAmountMinor_) throw InsuranceExceededException("claim exceeds coverage"); return amount;
}

long long Insurance::payOut(long long amount) {
    if (amount > coverageAmountMinor_) throw InsuranceExceededException("payout exceeds coverage"); coverageAmountMinor_ -= amount; return amount;
}

bool Insurance::validate() {
    valid_ = !policyNumber_.empty() && coverageAmountMinor_ > 0; return valid_;
}

std::string Insurance::describe() const {
    return policyNumber_ + " coverage=" + std::to_string(coverageAmountMinor_) + " premium=" + std::to_string(premiumMinor_);
}

} // namespace postal
