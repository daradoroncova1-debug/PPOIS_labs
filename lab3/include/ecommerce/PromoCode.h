#ifndef ECOMMERCE_PROMOCODE_H
#define ECOMMERCE_PROMOCODE_H

#include <string>
#include <vector>

namespace ecommerce {
    class Customer;
    class Discount;
    class Order;
} // namespace ecommerce


namespace ecommerce {

// Класс PromoCode
class PromoCode {
public:
    PromoCode() = default;
    virtual ~PromoCode() = default;
    bool validate(Customer* customer) const;
    bool apply(Order* order);
    std::string describe() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::vector<std::string>& getApplicableCategories() const { return applicableCategories_; }
    std::vector<std::string>& getApplicableCategories() { return applicableCategories_; }
    void setApplicableCategories(const std::vector<std::string>& v) { applicableCategories_ = v; }
    const bool& getFirstOrderOnly() const { return firstOrderOnly_; }
    bool& getFirstOrderOnly() { return firstOrderOnly_; }
    void setFirstOrderOnly(const bool& v) { firstOrderOnly_ = v; }
    Discount* getDiscount() const { return discount_; }
    void setDiscount(Discount* v) { discount_ = v; }
    const int& getUsesToday() const { return usesToday_; }
    int& getUsesToday() { return usesToday_; }
    void setUsesToday(const int& v) { usesToday_ = v; }

protected:
    std::string code_; // промо-код
    std::vector<std::string> applicableCategories_; // применимые категории
    bool firstOrderOnly_ = false; // только первый заказ
    Discount* discount_ = nullptr; // скидка
    int usesToday_ = 0; // использовано сегодня
};

} // namespace ecommerce

#endif // ECOMMERCE_PROMOCODE_H
