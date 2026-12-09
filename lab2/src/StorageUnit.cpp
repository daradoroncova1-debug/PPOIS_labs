#include "postal/StorageUnit.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void StorageUnit::store(MailItem* item) {
    if (occupied_) throw PostalException("unit occupied"); assignedItem_ = item; occupied_ = true;
}

MailItem* StorageUnit::retrieve() {
    if (!occupied_) throw PostalException("unit empty"); MailItem* out = assignedItem_; assignedItem_ = nullptr; occupied_ = false; return out;
}

bool StorageUnit::isAvailable() const {
    return !occupied_;
}

} // namespace postal
