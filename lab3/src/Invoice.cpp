#include "ecommerce/Invoice.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Invoice::generate() {
    if (customer_ == nullptr) throw ECommerceException("null customer"); number_ = "INV" + std::to_string(std::time(nullptr)); issueDate_ = std::time(nullptr); taxAmountMinor_ = calculateTax(); totalMinor_ += taxAmountMinor_;
}

long long Invoice::calculateTax() const {
    return totalMinor_ * 20 / 100;
}

void Invoice::sendToCustomer() {
    if (number_.empty()) throw ECommerceException("invoice not generated"); if (customer_ == nullptr) throw ECommerceException("null customer");
}

void Invoice::markPaid() {
    if (paid_) throw ECommerceException("already paid"); paid_ = true;
}

std::string Invoice::describe() const {
    return number_ + " total=" + std::to_string(totalMinor_) + (paid_ ? " [paid]" : " [due]");
}

} // namespace ecommerce
