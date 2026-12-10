#include "ecommerce/DigitalProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money DigitalProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long fee = static_cast<long long>(fileSizeMB_ * 10); return Money(base + fee, price_.getCurrencyCode(), price_.getPrecision());
}

std::string DigitalProduct::generateDownloadLink(const std::string& customerId) {
    if (customerId.empty()) throw InvalidCredentialsException("empty customer"); if (downloadUrl_.empty()) throw ECommerceException("no url"); return downloadUrl_ + "?token=" + customerId + "&lic=" + license_;
}

void DigitalProduct::revokeLicense(const std::string& customerId) {
    if (customerId.empty()) throw InvalidCredentialsException("empty customer"); license_ = "revoked:" + customerId;
}

std::string DigitalProduct::describe() const {
    return "Digital[" + name_ + "," + format_ + "] " + price_.format();
}

bool DigitalProduct::validate() const {
    if (downloadUrl_.empty()) return false; return Product::validate();
}

} // namespace ecommerce
