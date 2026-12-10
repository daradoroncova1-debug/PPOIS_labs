#ifndef ECOMMERCE_RECEIPT_H
#define ECOMMERCE_RECEIPT_H

#include <ctime>
#include <string>

namespace ecommerce {
    class Order;
} // namespace ecommerce

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс Receipt
class Receipt {
public:
    Receipt() = default;
    virtual ~Receipt() = default;
    void generate();
    std::string format() const;
    bool sendByEmail(const std::string& email);
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Order* getOrder() const { return order_; }
    void setOrder(Order* v) { order_ = v; }
    const Money& getAmount() const { return amount_; }
    Money& getAmount() { return amount_; }
    void setAmount(const Money& v) { amount_ = v; }
    const std::string& getPaymentMethod() const { return paymentMethod_; }
    std::string& getPaymentMethod() { return paymentMethod_; }
    void setPaymentMethod(const std::string& v) { paymentMethod_ = v; }
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }

protected:
    std::string id_; // идентификатор чека
    Order* order_ = nullptr; // заказ
    Money amount_; // сумма
    std::string paymentMethod_; // способ оплаты
    long long timestamp_ = 0; // время
};

} // namespace ecommerce

#endif // ECOMMERCE_RECEIPT_H
