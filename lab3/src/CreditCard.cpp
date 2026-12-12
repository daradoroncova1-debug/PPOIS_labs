#include "ecommerce/CreditCard.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool CreditCard::validate() {
    if (cardNumber_.size() < 13 || cardNumber_.size() > 19) throw InvalidPaymentException("bad card number"); if (cvv_.size() != 3) throw InvalidPaymentException("bad cvv"); if (expiry_.empty()) throw InvalidPaymentException("bad expiry"); return true;
}

bool CreditCard::charge(long long amount) {
    if (!validate()) throw PaymentDeclinedException("card invalid"); if (amount <= 0) throw InvalidPaymentException("bad amount"); if (amount > 10000000) throw PaymentDeclinedException("limit exceeded"); return true;
}

bool CreditCard::refund(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); return true;
}

std::string CreditCard::describe() const {
    std::string last4 = cardNumber_.size() >= 4 ? cardNumber_.substr(cardNumber_.size() - 4) : cardNumber_; return "CreditCard[****" + last4 + "]";
}

} // namespace ecommerce
