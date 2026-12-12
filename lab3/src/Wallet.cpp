#include "ecommerce/Wallet.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool Wallet::validate() {
    return balanceMinor_ >= 0 && !currency_.empty();
}

bool Wallet::charge(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); if (amount > balanceMinor_ - frozenAmount_) throw InsufficientFundsException("insufficient balance"); balanceMinor_ -= amount; return true;
}

bool Wallet::refund(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); balanceMinor_ += amount; return true;
}

void Wallet::topUp(long long amount) {
    if (amount <= 0) throw InvalidPaymentException("bad amount"); balanceMinor_ += amount;
}

std::string Wallet::describe() const {
    return "Wallet[" + currency_ + "," + std::to_string(balanceMinor_) + "]";
}

} // namespace ecommerce
