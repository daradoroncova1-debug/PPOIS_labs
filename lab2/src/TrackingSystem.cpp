#include "postal/TrackingSystem.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void TrackingSystem::logEvent(const std::string& trackingNumber, TrackingEvent* event) {
    events_[trackingNumber].push_back(event); lastSync_ = std::time(nullptr);
}

std::vector<TrackingEvent*> TrackingSystem::getHistory(const std::string& trackingNumber) const {
    auto it = events_.find(trackingNumber); if (it == events_.end()) return {}; return it->second;
}

std::string TrackingSystem::getCurrentStatus(const std::string& trackingNumber) const {
    auto it = events_.find(trackingNumber); if (it == events_.end() || it->second.empty()) return "unknown"; return it->second.back()->format();
}

void TrackingSystem::subscribe(const std::string& trackingNumber) {
    subscribers_.push_back(trackingNumber);
}

void TrackingSystem::unsubscribe(const std::string& trackingNumber) {
    auto it = std::find(subscribers_.begin(), subscribers_.end(), trackingNumber); if (it != subscribers_.end()) subscribers_.erase(it);
}

std::string TrackingSystem::generateReport() const {
    return "events=" + std::to_string(events_.size()) + "; subs=" + std::to_string(subscribers_.size());
}

} // namespace postal
