#include "postal/ForwardingRecord.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void ForwardingRecord::log() {
    forwardedAt_ = std::time(nullptr);
}

void ForwardingRecord::chain(PostOffice* next) {
    fromOffice_ = toOffice_; toOffice_ = next; forwardedAt_ = std::time(nullptr);
}

std::string ForwardingRecord::describe() const {
    return "Forward[" + (mailItem_ ? mailItem_->getId() : "null") + "]";
}

bool ForwardingRecord::validate() const {
    return fromOffice_ != nullptr && toOffice_ != nullptr;
}

} // namespace postal
