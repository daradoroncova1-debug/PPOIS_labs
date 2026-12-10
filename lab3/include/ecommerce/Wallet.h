#ifndef ECOMMERCE_WALLET_H
#define ECOMMERCE_WALLET_H

#include <string>

#include "ecommerce/PaymentMethod.h"

namespace ecommerce {

// Класс Wallet (наследник PaymentMethod)
class Wallet : public PaymentMethod {
public:
    Wallet() = default;
    virtual ~Wallet() = default;
    bool validate() override;
    bool charge(long long amount) override;
    bool refund(long long amount) override;
    void topUp(long long amount);
    std::string describe() const override;
    const long long& getBalanceMinor() const { return balanceMinor_; }
    long long& getBalanceMinor() { return balanceMinor_; }
    void setBalanceMinor(const long long& v) { balanceMinor_ = v; }
    const std::string& getCurrency() const { return currency_; }
    std::string& getCurrency() { return currency_; }
    void setCurrency(const std::string& v) { currency_ = v; }
    const long long& getFrozenAmount() const { return frozenAmount_; }
    long long& getFrozenAmount() { return frozenAmount_; }
    void setFrozenAmount(const long long& v) { frozenAmount_ = v; }

protected:
    long long balanceMinor_ = 0; // баланс в минорных
    std::string currency_; // валюта
    long long frozenAmount_ = 0; // заморожено
};

} // namespace ecommerce

#endif // ECOMMERCE_WALLET_H
