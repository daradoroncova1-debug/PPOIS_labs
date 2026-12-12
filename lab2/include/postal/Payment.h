#ifndef POSTAL_PAYMENT_H
#define POSTAL_PAYMENT_H

#include <ctime>
#include <string>


namespace postal {

// Класс Payment
class Payment {
public:
    Payment() = default;
    virtual ~Payment() = default;
    bool process();
    bool refund();
    bool verify() const;
    std::string describe() const;
    bool isSuccess() const;
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const std::string& getMethod() const { return method_; }
    std::string& getMethod() { return method_; }
    void setMethod(const std::string& v) { method_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }
    const std::string& getTransactionId() const { return transactionId_; }
    std::string& getTransactionId() { return transactionId_; }
    void setTransactionId(const std::string& v) { transactionId_ = v; }

protected:
    long long amountMinor_ = 0; // сумма
    std::string method_; // способ
    std::string status_; // статус
    long long timestamp_ = 0; // время
    std::string transactionId_; // ид транзакции
};

} // namespace postal

#endif // POSTAL_PAYMENT_H
