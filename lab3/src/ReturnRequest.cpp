#include "ecommerce/ReturnRequest.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void ReturnRequest::submit() {
    if (order_ == nullptr) throw ECommerceException("null order"); id_ = "RET" + std::to_string(std::time(nullptr)); requestedAt_ = std::time(nullptr); status_ = "submitted";
}

void ReturnRequest::approve(Manager* m) {
    if (m == nullptr) throw ECommerceException("null manager"); if (status_ != "submitted") throw ECommerceException("not submitted"); status_ = "approved";
}

void ReturnRequest::reject(const std::string& r) {
    if (status_ != "submitted") throw ECommerceException("not submitted"); status_ = "rejected:" + r;
}

long long ReturnRequest::processRefund() {
    if (status_ != "approved") throw ECommerceException("not approved"); long long total = 0; for (auto it : items_) if (it) { it->calculateTotal(); total += it->getLineTotalMinor(); } status_ = "refunded"; return total;
}

std::string ReturnRequest::describe() const {
    return id_ + " [" + status_ + "] items=" + std::to_string(items_.size());
}

} // namespace ecommerce
