#include "postal/Invoice.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Invoice::addItem(const std::string& desc, long long amount) {
    items_.emplace_back(desc, amount); totalMinor_ += amount;
}

long long Invoice::calculateTotal() const {
    return totalMinor_;
}

void Invoice::issue() {
    if (issuedTo_ == nullptr) throw PostalException("null recipient"); invoiceNumber_ = "INV" + std::to_string(std::time(nullptr)); issueDate_ = std::time(nullptr);
}

void Invoice::pay(Payment& p) {
    if (p.getAmountMinor() != totalMinor_) throw PostalException("payment mismatch"); p.process();
}

std::string Invoice::describe() const {
    return invoiceNumber_ + " total=" + std::to_string(totalMinor_);
}

} // namespace postal
