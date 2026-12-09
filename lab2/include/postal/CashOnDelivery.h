#ifndef POSTAL_CASHONDELIVERY_H
#define POSTAL_CASHONDELIVERY_H

#include <string>

namespace postal {
    class Payment;
} // namespace postal


namespace postal {

// Класс CashOnDelivery
class CashOnDelivery {
public:
    CashOnDelivery() = default;
    virtual ~CashOnDelivery() = default;
    bool collect();
    void release(const std::string& toRecipient);
    void refund(const std::string& toSender);
    void setStatus(const std::string& s);
    std::string describe() const;
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const std::string& getPaymentMethod() const { return paymentMethod_; }
    std::string& getPaymentMethod() { return paymentMethod_; }
    void setPaymentMethod(const std::string& v) { paymentMethod_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    Payment* getPaymentRef() const { return paymentRef_; }
    void setPaymentRef(Payment* v) { paymentRef_ = v; }

protected:
    long long amountMinor_ = 0; // сумма наложенного платежа
    std::string paymentMethod_; // способ оплаты
    std::string status_; // статус
    Payment* paymentRef_ = nullptr; // ссылка на платёж
};

} // namespace postal

#endif // POSTAL_CASHONDELIVERY_H
