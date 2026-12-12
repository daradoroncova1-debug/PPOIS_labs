#ifndef ECOMMERCE_CRYPTOPAYMENT_H
#define ECOMMERCE_CRYPTOPAYMENT_H

#include <string>

#include "ecommerce/PaymentMethod.h"

namespace ecommerce {

// Класс CryptoPayment (наследник PaymentMethod)
class CryptoPayment : public PaymentMethod {
public:
    CryptoPayment() = default;
    virtual ~CryptoPayment() = default;
    bool validate() override;
    bool charge(long long amount) override;
    bool refund(long long amount) override;
    std::string describe() const override;
    const std::string& getWalletAddress() const { return walletAddress_; }
    std::string& getWalletAddress() { return walletAddress_; }
    void setWalletAddress(const std::string& v) { walletAddress_ = v; }
    const std::string& getNetwork() const { return network_; }
    std::string& getNetwork() { return network_; }
    void setNetwork(const std::string& v) { network_ = v; }
    const std::string& getTxHash() const { return txHash_; }
    std::string& getTxHash() { return txHash_; }
    void setTxHash(const std::string& v) { txHash_ = v; }
    const int& getConfirmations() const { return confirmations_; }
    int& getConfirmations() { return confirmations_; }
    void setConfirmations(const int& v) { confirmations_ = v; }

protected:
    std::string walletAddress_; // адрес кошелька
    std::string network_; // сеть
    std::string txHash_; // хэш транзакции
    int confirmations_ = 0; // подтверждений
};

} // namespace ecommerce

#endif // ECOMMERCE_CRYPTOPAYMENT_H
