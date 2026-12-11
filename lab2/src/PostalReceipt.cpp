#include "postal/PostalReceipt.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void PostalReceipt::issue() {
    if (issuedTo_ == nullptr) throw PostalException("null recipient"); issueDate_ = std::time(nullptr); receiptNumber_ = "R" + std::to_string(issueDate_);
}

PostalReceipt* PostalReceipt::duplicate() {
    return new PostalReceipt(receiptNumber_ + "-DUP", issuedTo_, amountMinor_, issueDate_, forItem_);
}

std::string PostalReceipt::describe() const {
    return receiptNumber_ + " amount=" + std::to_string(amountMinor_);
}

void PostalReceipt::archive() {
    receiptNumber_ = "ARCH:" + receiptNumber_;
}

} // namespace postal
