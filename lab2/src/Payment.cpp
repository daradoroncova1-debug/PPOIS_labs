#include "postal/Payment.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

bool Payment::process() {
    if (amountMinor_ <= 0) throw PostalException("bad amount"); status_ = "processed"; timestamp_ = std::time(nullptr); transactionId_ = "TX" + std::to_string(timestamp_); return true;
}

bool Payment::refund() {
    if (status_ != "processed") throw PostalException("cannot refund"); status_ = "refunded"; return true;
}

bool Payment::verify() const {
    return status_ == "processed" && !transactionId_.empty();
}

std::string Payment::describe() const {
    return std::to_string(amountMinor_) + " " + method_ + " " + status_ + " " + transactionId_;
}

bool Payment::isSuccess() const {
    return status_ == "processed";
}

} // namespace postal
