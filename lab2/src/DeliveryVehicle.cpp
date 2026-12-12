#include "postal/DeliveryVehicle.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void DeliveryVehicle::load(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); long long cur = 0; for (auto it : loadedItems_) cur += it->getWeight().getGrams(); if (cur + item->getWeight().getGrams() > capacityGrams_) throw PostalException("vehicle overload"); loadedItems_.push_back(item);
}

void DeliveryVehicle::unload(MailItem* item) {
    auto it = std::find(loadedItems_.begin(), loadedItems_.end(), item); if (it != loadedItems_.end()) loadedItems_.erase(it);
}

void DeliveryVehicle::startRoute() {
    if (!assignedRoute_) throw PostalException("no route"); if (!driver_) throw PostmanNotAvailableException("no driver");
}

bool DeliveryVehicle::maintenanceCheck() const {
    return !plateNumber_.empty() && capacityGrams_ > 0;
}

std::string DeliveryVehicle::reportStatus() const {
    return plateNumber_ + " " + type_ + " load=" + std::to_string(loadedItems_.size());
}

} // namespace postal
