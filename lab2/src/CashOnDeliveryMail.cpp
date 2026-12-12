#include "postal/CashOnDeliveryMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money CashOnDeliveryMail::calculatePostage() {
    long long base = 2000; long long codFee = cod_.getAmountMinor() / 100; long long total = base + codFee + weight_.getGrams() * 2; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

bool CashOnDeliveryMail::collectPayment() {
    bool ok = cod_.collect(); paymentStatus_ = cod_.describe(); return ok;
}

void CashOnDeliveryMail::releaseToRecipient(const std::string& recipientName) {
    if (!releaseAuthorized_) throw PostalException("release not authorized"); cod_.release(recipientName); heldAtOffice_ = false; status_.advance("delivered");
}

void CashOnDeliveryMail::refund() {
    cod_.refund("sender"); paymentStatus_ = "refunded";
}

std::string CashOnDeliveryMail::describe() const {
    return "CoDMail[" + cod_.describe() + "] " + getDescription();
}

} // namespace postal
