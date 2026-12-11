#include "ecommerce/ExpressShipping.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long ExpressShipping::calculateRate(long long weight) const {
    long long base = baseRateMinor_ * 2 + weight / 50; if (overnight_) base += 5000; return base;
}

bool ExpressShipping::isOvernight() const {
    return overnight_;
}

std::string ExpressShipping::describe() const {
    return std::string("Express[") + (overnight_ ? "ON" : "2DAY") + "]";
}

} // namespace ecommerce
