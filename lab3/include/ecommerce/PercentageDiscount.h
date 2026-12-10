#ifndef ECOMMERCE_PERCENTAGEDISCOUNT_H
#define ECOMMERCE_PERCENTAGEDISCOUNT_H

#include <string>

#include "ecommerce/Discount.h"

namespace ecommerce {

// Класс PercentageDiscount (наследник Discount)
class PercentageDiscount : public Discount {
public:
    PercentageDiscount() = default;
    virtual ~PercentageDiscount() = default;
    long long apply(long long amount) const override;
    std::string describe() const override;
    const int& getPercent() const { return percent_; }
    int& getPercent() { return percent_; }
    void setPercent(const int& v) { percent_ = v; }
    const long long& getMaxAmountMinor() const { return maxAmountMinor_; }
    long long& getMaxAmountMinor() { return maxAmountMinor_; }
    void setMaxAmountMinor(const long long& v) { maxAmountMinor_ = v; }

protected:
    int percent_ = 0; // процент скидки
    long long maxAmountMinor_ = 0; // макс. скидка
};

} // namespace ecommerce

#endif // ECOMMERCE_PERCENTAGEDISCOUNT_H
