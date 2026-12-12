#include "postal/MailCategory.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

long long MailCategory::calculateRate(long long grams) const {
    if (grams > maxWeightGrams_) throw OverweightParcelException("exceeds category " + name_); long long rate = baseRateMinor_ + (grams / 100) * 50; return rate;
}

std::string MailCategory::describe() const {
    return name_ + " [" + code_ + "] max=" + std::to_string(maxWeightGrams_) + "g";
}

bool MailCategory::isWithinCategory(long long grams) const {
    return grams <= maxWeightGrams_;
}

std::string MailCategory::formatCode() const {
    return code_ + "-" + name_;
}

} // namespace postal
