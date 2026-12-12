#ifndef ECOMMERCE_FIXEDDISCOUNT_H
#define ECOMMERCE_FIXEDDISCOUNT_H

#include <string>

#include "ecommerce/Discount.h"

namespace ecommerce {

// Класс FixedDiscount (наследник Discount)
class FixedDiscount : public Discount {
public:
    FixedDiscount() = default;
    virtual ~FixedDiscount() = default;
    long long apply(long long amount) const override;
    std::string describe() const override;
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const long long& getMinOrderMinor() const { return minOrderMinor_; }
    long long& getMinOrderMinor() { return minOrderMinor_; }
    void setMinOrderMinor(const long long& v) { minOrderMinor_ = v; }

protected:
    long long amountMinor_ = 0; // фиксированная скидка
    long long minOrderMinor_ = 0; // минимальный заказ
};

} // namespace ecommerce

#endif // ECOMMERCE_FIXEDDISCOUNT_H
