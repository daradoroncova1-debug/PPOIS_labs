#ifndef ECOMMERCE_CREDITCARD_H
#define ECOMMERCE_CREDITCARD_H

#include <string>

#include "ecommerce/Address.h"
#include "ecommerce/PaymentMethod.h"

namespace ecommerce {

// Класс CreditCard (наследник PaymentMethod)
class CreditCard : public PaymentMethod {
public:
    CreditCard() = default;
    virtual ~CreditCard() = default;
    bool validate() override;
    bool charge(long long amount) override;
    bool refund(long long amount) override;
    std::string describe() const override;
    const std::string& getCardNumber() const { return cardNumber_; }
    std::string& getCardNumber() { return cardNumber_; }
    void setCardNumber(const std::string& v) { cardNumber_ = v; }
    const std::string& getExpiry() const { return expiry_; }
    std::string& getExpiry() { return expiry_; }
    void setExpiry(const std::string& v) { expiry_ = v; }
    const std::string& getCvv() const { return cvv_; }
    std::string& getCvv() { return cvv_; }
    void setCvv(const std::string& v) { cvv_ = v; }
    const std::string& getHolder() const { return holder_; }
    std::string& getHolder() { return holder_; }
    void setHolder(const std::string& v) { holder_ = v; }
    const Address& getBillingAddress() const { return billingAddress_; }
    Address& getBillingAddress() { return billingAddress_; }
    void setBillingAddress(const Address& v) { billingAddress_ = v; }

protected:
    std::string cardNumber_; // номер карты
    std::string expiry_; // срок действия
    std::string cvv_; // CVV
    std::string holder_; // владелец
    Address billingAddress_; // адрес биллинга
};

} // namespace ecommerce

#endif // ECOMMERCE_CREDITCARD_H
