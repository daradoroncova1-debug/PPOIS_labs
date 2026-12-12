#include "ecommerce/CryptoPayment.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool CryptoPayment::validate() {
    if (walletAddress_.empty() || network_.empty()) throw InvalidPaymentException("bad crypto"); return confirmations_ >= 3;
}

bool CryptoPayment::charge(long long amount) {
    if (!validate()) throw PaymentDeclinedException("crypto unconfirmed"); if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

bool CryptoPayment::refund(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

std::string CryptoPayment::describe() const {
    return "Crypto[" + network_ + "," + std::to_string(confirmations_) + "conf]";
}

} // namespace ecommerce
