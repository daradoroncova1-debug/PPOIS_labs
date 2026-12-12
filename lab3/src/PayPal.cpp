#include "ecommerce/PayPal.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool PayPal::validate() {
    if (email_.empty() || token_.empty()) throw InvalidPaymentException("bad paypal"); return verified_;
}

bool PayPal::charge(long long amount) {
    if (!validate()) throw PaymentDeclinedException("paypal invalid"); if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

bool PayPal::refund(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

std::string PayPal::describe() const {
    return "PayPal[" + email_ + "]";
}

} // namespace ecommerce
