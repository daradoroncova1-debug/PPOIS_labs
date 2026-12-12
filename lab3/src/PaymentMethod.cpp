#include "ecommerce/PaymentMethod.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool PaymentMethod::charge(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

bool PaymentMethod::refund(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

} // namespace ecommerce
