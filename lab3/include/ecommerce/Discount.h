#ifndef ECOMMERCE_DISCOUNT_H
#define ECOMMERCE_DISCOUNT_H

#include <ctime>
#include <string>


namespace ecommerce {

// Класс Discount — АБСТРАКТНЫЙ
class Discount {
public:
    Discount() = default;
    virtual ~Discount() = default;
    virtual long long apply(long long amount) const;
    bool isValid() const;
    virtual std::string describe() const = 0;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const long long& getValidUntil() const { return validUntil_; }
    long long& getValidUntil() { return validUntil_; }
    void setValidUntil(const long long& v) { validUntil_ = v; }
    const std::string& getDescription() const { return description_; }
    std::string& getDescription() { return description_; }
    void setDescription(const std::string& v) { description_ = v; }

protected:
    std::string code_; // код
    long long validUntil_ = 0; // действует до
    std::string description_; // описание
};

} // namespace ecommerce

#endif // ECOMMERCE_DISCOUNT_H
