#include "postal/RegisteredMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money RegisteredMail::calculatePostage() {
    long long base = 1500; if (signatureRequired_) base += 500; return Money(base, postage_.getAmount().getCurrencyCode(), 2);
}

void RegisteredMail::requireSignature() {
    signatureRequired_ = true; status_.setSignatureRequired(true);
}

bool RegisteredMail::verifyRegistration() const {
    return !registrationNumber_.empty() && registeredAt_ > 0;
}

std::string RegisteredMail::describe() const {
    return "Registered[" + registrationNumber_ + "] " + getDescription();
}

} // namespace postal
