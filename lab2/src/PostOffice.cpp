#include "postal/PostOffice.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void PostOffice::acceptMail(MailItem* item) {
    if (!isOpen_) throw PostOfficeClosedException("office closed"); if (item == nullptr) throw InvalidMailDataException("null"); item->updateStatus("accepted-at:" + code_);
}

Stamp PostOffice::issueStamps(long long denominationMinor, int qty) {
    if (!isOpen_) throw PostOfficeClosedException("office closed"); Stamp s(denominationMinor, "standard", 2025, address_.getCountry(), "SN" + std::to_string(stampInventory_.size())); for (int i = 0; i < qty; ++i) stampInventory_.push_back(s); return s;
}

void PostOffice::processCashOnDelivery(CashOnDeliveryMail* mail) {
    if (mail == nullptr) throw InvalidMailDataException("null"); mail->collectPayment();
}

void PostOffice::open() {
    isOpen_ = true;
}

void PostOffice::close() {
    isOpen_ = false;
}

void PostOffice::registerSender(Sender* s) {
    if (s == nullptr) throw PostalException("null sender"); s->registerAccount(); staff_.push_back(s);
}

void PostOffice::assignPostman(MailItem* item, Postman* p) {
    if (item == nullptr || p == nullptr) throw PostalException("null"); std::vector<MailItem*> bag; bag.push_back(item); p->loadBag(bag);
}

} // namespace postal
