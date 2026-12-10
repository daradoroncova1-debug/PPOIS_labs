#ifndef ECOMMERCE_PAYMENT_H
#define ECOMMERCE_PAYMENT_H

#include <ctime>
#include <string>

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс Payment
class Payment {
public:
    Payment() = default;
    virtual ~Payment() = default;
    void process();
    void refund();
    bool verify() const;
    std::string describe() const;
    bool isSuccess() const;
    const Money& getAmount() const { return amount_; }
    Money& getAmount() { return amount_; }
    void setAmount(const Money& v) { amount_ = v; }
    const std::string& getMethod() const { return method_; }
    std::string& getMethod() { return method_; }
    void setMethod(const std::string& v) { method_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const std::string& getTransactionId() const { return transactionId_; }
    std::string& getTransactionId() { return transactionId_; }
    void setTransactionId(const std::string& v) { transactionId_ = v; }
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }
    const std::string& getOrderId() const { return orderId_; }
    std::string& getOrderId() { return orderId_; }
    void setOrderId(const std::string& v) { orderId_ = v; }

protected:
    Money amount_; // сумма
    std::string method_; // способ оплаты
    std::string status_; // статус
    std::string transactionId_; // ид транзакции
    long long timestamp_ = 0; // время
    std::string orderId_; // ид заказа
};

} // namespace ecommerce

#endif // ECOMMERCE_PAYMENT_H
