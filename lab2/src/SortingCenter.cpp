#include "postal/SortingCenter.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void SortingCenter::receiveBatch(const std::vector<MailItem*>& batch) {
    if (static_cast<long long>(batch.size()) > capacity_) throw PostalException("over capacity"); incomingCount_ += batch.size();
}

void SortingCenter::sortToDestinations() {
    for (auto& z : zones_) (void)z.checkCapacity();
}

void SortingCenter::dispatchToOffices() {
    incomingCount_ = 0;
}

void SortingCenter::registerZone(const StorageZone& z) {
    zones_.push_back(z);
}

std::string SortingCenter::reportThroughput() const {
    return code_ + " incoming=" + std::to_string(incomingCount_) + "; zones=" + std::to_string(zones_.size());
}

} // namespace postal
