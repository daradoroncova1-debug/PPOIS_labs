#include "postal/Route.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Route::addStop(const Address& stop) {
    if (!stop.validate()) throw InvalidAddressException("bad stop"); stops_.push_back(stop); distance_ += 5.0; estimatedTime_ += 600;
}

double Route::calculateDistance() {
    distance_ = stops_.size() * 5.0; return distance_;
}

void Route::optimize() {
    std::sort(stops_.begin(), stops_.end(), [](const Address& a, const Address& b){ return a.getCity() < b.getCity(); }); estimatedTime_ /= 2;
}

long long Route::getEstimatedTime() const {
    return estimatedTime_;
}

std::string Route::describe() const {
    return routeId_ + " stops=" + std::to_string(stops_.size()) + " dist=" + std::to_string(distance_);
}

} // namespace postal
