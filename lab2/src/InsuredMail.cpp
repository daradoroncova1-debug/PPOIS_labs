#include "postal/InsuredMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money InsuredMail::calculatePostage() {
    long long base = 2500; long long ins = insurance_.calculatePremium(5); long long total = base + ins; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

long long InsuredMail::calculatePremium() {
    return insurance_.calculatePremium(5);
}

long long InsuredMail::fileClaim(const std::string& reason) {
    if (!claimEligible_) throw PostalException("claim not eligible"); return insurance_.fileClaim(reason, declaredValueMinor_);
}

long long InsuredMail::compensateIfLost() {
    if (status_.isTerminal() == false) throw PostalException("not terminal"); return insurance_.payOut(declaredValueMinor_);
}

std::string InsuredMail::describe() const {
    return "Insured[" + policyNumber_ + "," + std::to_string(declaredValueMinor_) + "] " + getDescription();
}

} // namespace postal
