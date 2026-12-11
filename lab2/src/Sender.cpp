#include "postal/Sender.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Sender::sendMail(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null item"); item->updateStatus("accepted"); sentItems_.push_back(item);
}

std::string Sender::trackMail(const TrackingNumber& tn) const {
    for (auto it : sentItems_) if (it->getTrackingNumber().format() == tn.format()) return it->getStatus().format(); throw InvalidTrackingNumberException(tn.format());
}

void Sender::requestReturn(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->returnToSender();
}

void Sender::payPostage(long long amountMinor) {
    if (amountMinor <= 0) throw PostalException("bad amount"); creditBalanceMinor_ -= amountMinor;
}

void Sender::registerAccount() {
    registeredAt_ = std::time(nullptr); accountNumber_ = "S" + std::to_string(registeredAt_);
}

} // namespace postal
