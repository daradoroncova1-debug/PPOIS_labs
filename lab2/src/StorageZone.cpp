#include "postal/StorageZone.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void StorageZone::addItem(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); if (static_cast<long long>(items_.size()) >= capacity_) throw PostalException("zone full"); items_.push_back(item);
}

void StorageZone::removeItem(MailItem* item) {
    auto it = std::find(items_.begin(), items_.end(), item); if (it != items_.end()) items_.erase(it);
}

bool StorageZone::checkCapacity() const {
    return static_cast<long long>(items_.size()) < capacity_;
}

void StorageZone::assignUnit(MailItem* item) {
    for (auto& u : units_) if (u.isAvailable()) { u.store(item); return; } throw PostalException("no available unit");
}

} // namespace postal
