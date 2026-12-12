#include "postal/InternationalMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money InternationalMail::calculatePostage() {
    long long base = 4000; long long customsFee = 1000; long long total = base + customsFee + weight_.getGrams() * 5; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

long long InternationalMail::calculateInternationalFee() const {
    return 1000 + weight_.getGrams() * 5;
}

void InternationalMail::passCustoms(CustomsOfficer& officer) {
    if (!requiresCustoms_) return; officer.clearCustoms(&customs_); status_.advance("customs-cleared");
}

bool InternationalMail::validateCustoms() const {
    if (!requiresCustoms_) return true; return customs_.validate();
}

std::string InternationalMail::describe() const {
    return "International[" + originCountry_ + "->" + destCountry_ + "] " + getDescription();
}

} // namespace postal
