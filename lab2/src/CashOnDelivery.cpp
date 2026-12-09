#include "postal/CashOnDelivery.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

bool CashOnDelivery::collect() {
    if (amountMinor_ <= 0) throw PostalException("no CoD amount"); status_ = "collected"; return true;
}

void CashOnDelivery::release(const std::string& toRecipient) {
    if (status_ != "collected") throw PostalException("not collected yet"); status_ = "released:" + toRecipient;
}

void CashOnDelivery::refund(const std::string& toSender) {
    if (status_ != "collected") throw PostalException("cannot refund"); status_ = "refunded:" + toSender;
}

void CashOnDelivery::setStatus(const std::string& s) {
    status_ = s;
}

std::string CashOnDelivery::describe() const {
    return "CoD " + std::to_string(amountMinor_) + " " + status_;
}

} // namespace postal
