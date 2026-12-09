#include "postal/Mailbox.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Mailbox::depositMail(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); if (static_cast<long long>(currentLoad_.size()) >= capacity_) throw PostalException("mailbox full"); currentLoad_.push_back(item);
}

std::vector<MailItem*> Mailbox::collectMail() {
    std::vector<MailItem*> out; out.swap(currentLoad_); lastCollectionTime_ = std::time(nullptr); return out;
}

bool Mailbox::isFull() const {
    return static_cast<long long>(currentLoad_.size()) >= capacity_;
}

void Mailbox::scheduleCollection() {
    lastCollectionTime_ = std::time(nullptr);
}

} // namespace postal
