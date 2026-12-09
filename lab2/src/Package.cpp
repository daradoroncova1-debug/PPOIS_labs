#include "postal/Package.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money Package::calculatePostage() {
    long long base = 3000; if (isLarge_) base += 1500; long long declaredCharge = declaredValueMinor_ / 1000; long long total = base + declaredCharge + weight_.getGrams() * 3; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

bool Package::verifyContents() const {
    return !dimensions_.empty() && declaredValueMinor_ > 0;
}

std::string Package::describe() const {
    return "Package[" + dimensions_ + "," + std::to_string(declaredValueMinor_) + "] " + getDescription();
}

void Package::signFor(const std::string& signature) {
    requiresSignature_ = true; status_.advance("signed:" + signature);
}

} // namespace postal
