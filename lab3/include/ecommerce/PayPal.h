#ifndef ECOMMERCE_PAYPAL_H
#define ECOMMERCE_PAYPAL_H

#include <string>

#include "ecommerce/PaymentMethod.h"

namespace ecommerce {

// Класс PayPal (наследник PaymentMethod)
class PayPal : public PaymentMethod {
public:
    PayPal() = default;
    virtual ~PayPal() = default;
    bool validate() override;
    bool charge(long long amount) override;
    bool refund(long long amount) override;
    std::string describe() const override;
    const std::string& getEmail() const { return email_; }
    std::string& getEmail() { return email_; }
    void setEmail(const std::string& v) { email_ = v; }
    const std::string& getToken() const { return token_; }
    std::string& getToken() { return token_; }
    void setToken(const std::string& v) { token_ = v; }
    const bool& getVerified() const { return verified_; }
    bool& getVerified() { return verified_; }
    void setVerified(const bool& v) { verified_ = v; }

protected:
    std::string email_; // email аккаунта
    std::string token_; // токен авторизации
    bool verified_ = false; // верифицирован
};

} // namespace ecommerce

#endif // ECOMMERCE_PAYPAL_H
