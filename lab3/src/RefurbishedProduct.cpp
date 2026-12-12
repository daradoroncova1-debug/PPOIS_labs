#include "ecommerce/RefurbishedProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money RefurbishedProduct::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long disc = base * 20 / 100; long long cert = certified_ ? 1000 : 0; return Money(base - disc + cert, price_.getCurrencyCode(), price_.getPrecision());
}

bool RefurbishedProduct::validateCertification() const {
    return certified_ && warrantyMonths_ > 0 && refurbishmentDate_ > 0;
}

std::string RefurbishedProduct::describe() const {
    return "Refurbished[" + name_ + "," + (certified_ ? "cert" : "uncert") + "]";
}

} // namespace ecommerce
