#include "postal/DeliveryZone.h"
#include "postal/exceptions.h"
#include "postal/postal.h"
#include <algorithm>

namespace postal {

long long DeliveryZone::calculateRate(const std::string &region) const {
  if (!includesArea(region))
    return baseRateMinor_ * 3;
  return baseRateMinor_;
}

std::string DeliveryZone::describe() const {
  return zoneCode_ + " (" + description_ + ")";
}

bool DeliveryZone::includesArea(const std::string &region) const {
  return std::any_of(coveredAreas_.begin(), coveredAreas_.end(),
                     [&](const auto &a) { return a == region; });
}

std::string DeliveryZone::format() const {
  return zoneCode_ + ":" + description_;
}

} // namespace postal
