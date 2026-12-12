#ifndef ECOMMERCE_SHIPPINGMETHOD_H
#define ECOMMERCE_SHIPPINGMETHOD_H

#include <string>


namespace ecommerce {

// Класс ShippingMethod — АБСТРАКТНЫЙ
class ShippingMethod {
public:
    ShippingMethod() = default;
    virtual ~ShippingMethod() = default;
    virtual long long calculateRate(long long weight) const;
    virtual std::string describe() const = 0;
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const long long& getBaseRateMinor() const { return baseRateMinor_; }
    long long& getBaseRateMinor() { return baseRateMinor_; }
    void setBaseRateMinor(const long long& v) { baseRateMinor_ = v; }
    const int& getEstimatedDays() const { return estimatedDays_; }
    int& getEstimatedDays() { return estimatedDays_; }
    void setEstimatedDays(const int& v) { estimatedDays_ = v; }

protected:
    std::string name_; // название способа
    long long baseRateMinor_ = 0; // базовый тариф
    int estimatedDays_ = 0; // оценка дней
};

} // namespace ecommerce

#endif // ECOMMERCE_SHIPPINGMETHOD_H
