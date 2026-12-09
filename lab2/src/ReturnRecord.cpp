#include "postal/ReturnRecord.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void ReturnRecord::process() {
    if (mailItem_ == nullptr) throw InvalidMailDataException("null"); mailItem_->returnToSender(); processedAt_ = std::time(nullptr); status_ = "processed";
}

void ReturnRecord::log() {
    status_ = "logged:" + reason_;
}

std::string ReturnRecord::describe() const {
    return "Return[" + reason_ + "] " + status_;
}

void ReturnRecord::approve() {
    if (status_ != "logged:" + reason_) throw PostalException("not logged"); status_ = "approved";
}

} // namespace postal
