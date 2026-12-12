#include "postal/PerishableMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money PerishableMail::calculatePostage() {
    long long base = 4500; long long cold = requiresColdChain_ ? 2000 : 0; long long total = base + cold + weight_.getGrams() * 4; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

bool PerishableMail::checkExpiry() const {
    return std::time(nullptr) < expiryTimestamp_;
}

bool PerishableMail::requiresColdChainTransport() const {
    return requiresColdChain_;
}

bool PerishableMail::validateStorage() const {
    if (!checkExpiry()) return false; if (requiresColdChain_ && storageTemperature_ > 8.0) return false; return true;
}

std::string PerishableMail::describe() const {
    return "Perishable[" + batchNumber_ + "," + std::to_string(storageTemperature_) + "C] " + getDescription();
}

} // namespace postal
