#include "ecommerce/Transaction.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Transaction::execute() {
    if (!amount_.isPositive()) throw ECommerceException("bad amount"); status_ = "executed"; timestamp_ = std::time(nullptr); id_ = "TXN" + std::to_string(timestamp_);
}

void Transaction::reverse() {
    if (status_ != "executed") throw ECommerceException("cannot reverse"); status_ = "reversed";
}

std::string Transaction::describe() const {
    return id_ + " " + amount_.format() + " " + type_ + " " + status_;
}

bool Transaction::isSuccess() const {
    return status_ == "executed";
}

} // namespace ecommerce
