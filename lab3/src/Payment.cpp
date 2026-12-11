#include "ecommerce/Payment.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Payment::process() {
    if (!amount_.isPositive()) throw InvalidPaymentException("bad amount"); status_ = "processed"; timestamp_ = std::time(nullptr); transactionId_ = "TX" + std::to_string(timestamp_);
}

void Payment::refund() {
    if (status_ != "processed") throw ECommerceException("cannot refund"); status_ = "refunded";
}

bool Payment::verify() const {
    return status_ == "processed" && !transactionId_.empty();
}

std::string Payment::describe() const {
    return amount_.format() + " " + method_ + " " + status_ + " " + transactionId_;
}

bool Payment::isSuccess() const {
    return status_ == "processed";
}

} // namespace ecommerce
