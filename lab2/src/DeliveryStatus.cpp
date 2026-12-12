#include "postal/DeliveryStatus.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void DeliveryStatus::advance(const std::string& newStatus) {
    history_.push_back(new TrackingEvent(std::time(nullptr), "", this, newStatus, "system")); currentStatus_ = newStatus; lastUpdated_ = std::time(nullptr);
}

void DeliveryStatus::revert() {
    if (history_.empty()) return; history_.pop_back(); currentStatus_ = history_.empty() ? "created" : history_.back()->getDescription();
}

std::string DeliveryStatus::format() const {
    return currentStatus_ + " (updated " + std::to_string(lastUpdated_) + ")";
}

bool DeliveryStatus::isTerminal() const {
    return currentStatus_ == "delivered" || currentStatus_ == "returned" || currentStatus_ == "lost";
}

void DeliveryStatus::logEvent(TrackingEvent* ev) {
    history_.push_back(ev); lastUpdated_ = std::time(nullptr);
}

} // namespace postal
