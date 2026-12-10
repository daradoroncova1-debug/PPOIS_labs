#ifndef ECOMMERCE_PAYMENTMETHOD_H
#define ECOMMERCE_PAYMENTMETHOD_H

#include <string>

namespace ecommerce {
    class Customer;
} // namespace ecommerce


namespace ecommerce {

// Класс PaymentMethod — АБСТРАКТНЫЙ
class PaymentMethod {
public:
    PaymentMethod() = default;
    virtual ~PaymentMethod() = default;
    virtual bool validate() = 0;
    virtual bool charge(long long amount);
    virtual bool refund(long long amount);
    virtual std::string describe() const = 0;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Customer* getOwner() const { return owner_; }
    void setOwner(Customer* v) { owner_ = v; }
    const bool& getIsDefault() const { return isDefault_; }
    bool& getIsDefault() { return isDefault_; }
    void setIsDefault(const bool& v) { isDefault_ = v; }
    const std::string& getType() const { return type_; }
    std::string& getType() { return type_; }
    void setType(const std::string& v) { type_ = v; }

protected:
    std::string id_; // идентификатор
    Customer* owner_ = nullptr; // владелец
    bool isDefault_ = false; // по умолчанию
    std::string type_; // тип
};

} // namespace ecommerce

#endif // ECOMMERCE_PAYMENTMETHOD_H
