#include "ecommerce/TrackingInfo.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void TrackingInfo::addEvent(const std::string& event, const GPSPosition& location) {
    if (event.empty()) throw ECommerceException("empty event"); events_.push_back(event); currentLocation_ = location; lastUpdate_ = std::time(nullptr);
}

std::string TrackingInfo::getCurrentStatus() const {
    return status_;
}

long long TrackingInfo::estimateDelivery() const {
    return lastUpdate_ + 86400 * 3;
}

std::string TrackingInfo::describe() const {
    return trackingNumber_ + " [" + status_ + "," + std::to_string(events_.size()) + " events]";
}

} // namespace ecommerce
