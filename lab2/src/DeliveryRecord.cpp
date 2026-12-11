#include "postal/DeliveryRecord.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void DeliveryRecord::archive() {
    if (mailItem_ == nullptr) throw InvalidMailDataException("null item"); mailItem_->archive();
}

DeliveryRecord* DeliveryRecord::retrieve(const std::string& id) {
    if (mailItem_ && mailItem_->getId() == id) return this; throw PostalException("not found");
}

bool DeliveryRecord::validate() const {
    return mailItem_ != nullptr && recipient_ != nullptr && deliveredAt_ > 0;
}

std::string DeliveryRecord::format() const {
    return "Delivery[" + mailItem_->getId() + "] @ " + std::to_string(deliveredAt_);
}

} // namespace postal
