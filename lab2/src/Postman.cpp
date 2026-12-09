#include "postal/Postman.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

bool Postman::deliver(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); if (!item->isDeliverable()) throw MailNotDeliveredException("not deliverable"); item->deliver(); return true;
}

std::vector<MailItem*> Postman::collectFromMailbox(Mailbox& box) {
    return box.collectMail();
}

void Postman::markUndeliverable(MailItem* item, const std::string& reason) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->updateStatus("undeliverable:" + reason);
}

void Postman::returnToOffice() {
    deliveryBag_.clear(); shiftStart_ = 0;
}

void Postman::loadBag(const std::vector<MailItem*>& items) {
    deliveryBag_ = items;
}

void Postman::signOff() {
    if (!deliveryBag_.empty()) throw PostalException("bag not empty"); shiftStart_ = 0;
}

} // namespace postal
