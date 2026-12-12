#include "postal/ExpressMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money ExpressMail::calculatePostage() {
    long long base = 6000; long long total = base + expressFeeMinor_; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

long long ExpressMail::calculateExpressFee() {
    expressFeeMinor_ = 3000; return expressFeeMinor_;
}

bool ExpressMail::isOverdue() const {
    return std::time(nullptr) > deliveryDeadline_ && !status_.isTerminal();
}

void ExpressMail::expedite() {
    expedited_ = true; deliveryDeadline_ = std::time(nullptr) + 3600; status_.advance("expedited");
}

std::string ExpressMail::describe() const {
    return "Express[" + std::to_string(deliveryDeadline_) + "] " + getDescription();
}

} // namespace postal
