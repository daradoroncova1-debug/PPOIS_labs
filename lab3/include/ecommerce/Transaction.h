#ifndef ECOMMERCE_TRANSACTION_H
#define ECOMMERCE_TRANSACTION_H

#include <ctime>
#include <string>

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс Transaction
class Transaction {
public:
    Transaction() = default;
    virtual ~Transaction() = default;
    void execute();
    void reverse();
    std::string describe() const;
    bool isSuccess() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const Money& getAmount() const { return amount_; }
    Money& getAmount() { return amount_; }
    void setAmount(const Money& v) { amount_ = v; }
    const std::string& getType() const { return type_; }
    std::string& getType() { return type_; }
    void setType(const std::string& v) { type_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }
    const std::string& getReference() const { return reference_; }
    std::string& getReference() { return reference_; }
    void setReference(const std::string& v) { reference_ = v; }

protected:
    std::string id_; // идентификатор
    Money amount_; // сумма
    std::string type_; // тип
    std::string status_; // статус
    long long timestamp_ = 0; // время
    std::string reference_; // ссылка
};

} // namespace ecommerce

#endif // ECOMMERCE_TRANSACTION_H
