#include "postal/TrackingEvent.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

std::string TrackingEvent::format() const {
    return "[" + std::to_string(timestamp_) + "] " + location_ + ": " + description_;
}

bool TrackingEvent::isSignificant() const {
    return description_.find("delivered") != std::string::npos || description_.find("lost") != std::string::npos || description_.find("returned") != std::string::npos;
}

void TrackingEvent::archive() {
    operatorName_ = "archive:" + operatorName_;
}

std::string TrackingEvent::describe() const {
    return format();
}

} // namespace postal
