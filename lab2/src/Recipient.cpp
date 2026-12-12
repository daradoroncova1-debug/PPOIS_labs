#include "postal/Recipient.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Recipient::receiveMail(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); receivedItems_.push_back(item); item->updateStatus("received");
}

void Recipient::signFor(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->updateStatus("signed-by-recipient");
}

void Recipient::refuse(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->returnToSender();
}

void Recipient::notify(Sender* s) {
    if (s == nullptr) throw PostalException("null sender"); /* would notify */ (void)s;
}

std::vector<MailItem*> Recipient::listReceived() const {
    return receivedItems_;
}

} // namespace postal
