#ifndef ECOMMERCE_EXPRESSSHIPPING_H
#define ECOMMERCE_EXPRESSSHIPPING_H

#include <string>

#include "ecommerce/ShippingMethod.h"

namespace ecommerce {

// Класс ExpressShipping (наследник ShippingMethod)
class ExpressShipping : public ShippingMethod {
public:
    ExpressShipping() = default;
    virtual ~ExpressShipping() = default;
    long long calculateRate(long long weight) const override;
    bool isOvernight() const;
    std::string describe() const override;
    const long long& getGuaranteedBy() const { return guaranteedBy_; }
    long long& getGuaranteedBy() { return guaranteedBy_; }
    void setGuaranteedBy(const long long& v) { guaranteedBy_ = v; }
    const bool& getOvernight() const { return overnight_; }
    bool& getOvernight() { return overnight_; }
    void setOvernight(const bool& v) { overnight_ = v; }

protected:
    long long guaranteedBy_ = 0; // гарантия к сроку
    bool overnight_ = false; // ночная доставка
};

} // namespace ecommerce

#endif // ECOMMERCE_EXPRESSSHIPPING_H
