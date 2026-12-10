#include "ecommerce/Receipt.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Receipt::generate() {
    if (order_ == nullptr) throw ECommerceException("null order"); id_ = "RCP" + std::to_string(std::time(nullptr)); timestamp_ = std::time(nullptr);
}

std::string Receipt::format() const {
    return id_ + " " + amount_.format() + " " + paymentMethod_;
}

bool Receipt::sendByEmail(const std::string& email) {
    if (email.empty()) throw ECommerceException("empty email"); if (id_.empty()) throw ECommerceException("receipt not generated"); return true;
}

} // namespace ecommerce
