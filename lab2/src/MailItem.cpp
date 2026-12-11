#include "postal/MailItem.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void MailItem::assignTrackingNumber(const TrackingNumber& tn) {
    if (!tn.validate()) throw InvalidTrackingNumberException(tn.format()); trackingNumber_ = tn;
}

void MailItem::updateStatus(const std::string& newStatus) {
    status_.advance(newStatus);
}

bool MailItem::deliver() {
    if (!isDeliverable()) throw MailNotDeliveredException("cannot deliver " + id_); status_.advance("delivered"); deliveredAt_ = std::time(nullptr); return true;
}

void MailItem::returnToSender() {
    status_.advance("returned"); deliveredAt_ = std::time(nullptr);
}

bool MailItem::isDeliverable() const {
    if (sender_ == nullptr || recipient_ == nullptr) return false; if (!recipientAddress_.validate()) return false; if (!postage_.isPaid()) return false; return true;
}

long long MailItem::getETA() const {
    long long base = 86400; if (priority_ == 1) return base / 4; if (priority_ == 2) return base / 2; if (priority_ == 3) return base; return base * 3;
}

std::string MailItem::getDescription() const {
    return id_ + " (" + trackingNumber_.format() + ")";
}

void MailItem::archive() {
    status_.advance("archived");
}

bool MailItem::validate() const {
    if (id_.empty()) return false; if (sender_ == nullptr || recipient_ == nullptr) return false; return senderAddress_.validate() && recipientAddress_.validate();
}

} // namespace postal
