#include "postal/DeliveryZone.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

long long DeliveryZone::calculateRate(const std::string& region) const {
    if (!includesArea(region)) return baseRateMinor_ * 3; return baseRateMinor_;
}

std::string DeliveryZone::describe() const {
    return zoneCode_ + " (" + description_ + ")";
}

bool DeliveryZone::includesArea(const std::string& region) const {
    for (const auto& a : coveredAreas_) if (a == region) return true; return false;
}

std::string DeliveryZone::format() const {
    return zoneCode_ + ":" + description_;
}

} // namespace postal
