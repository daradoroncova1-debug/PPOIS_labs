#ifndef ECOMMERCE_STANDARDSHIPPING_H
#define ECOMMERCE_STANDARDSHIPPING_H

#include <string>

#include "ecommerce/ShippingMethod.h"

namespace ecommerce {

// Класс StandardShipping (наследник ShippingMethod)
class StandardShipping : public ShippingMethod {
public:
    StandardShipping() = default;
    virtual ~StandardShipping() = default;
    long long calculateRate(long long weight) const override;
    std::string describe() const override;
    const long long& getMaxWeightGrams() const { return maxWeightGrams_; }
    long long& getMaxWeightGrams() { return maxWeightGrams_; }
    void setMaxWeightGrams(const long long& v) { maxWeightGrams_ = v; }
    const std::string& getZone() const { return zone_; }
    std::string& getZone() { return zone_; }
    void setZone(const std::string& v) { zone_ = v; }

protected:
    long long maxWeightGrams_ = 0; // максимальный вес
    std::string zone_; // зона доставки
};

} // namespace ecommerce

#endif // ECOMMERCE_STANDARDSHIPPING_H
