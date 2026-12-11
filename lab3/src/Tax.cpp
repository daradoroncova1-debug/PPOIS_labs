#include "ecommerce/Tax.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long Tax::calculate(long long amount) const {
    if (amount < 0) throw ECommerceException("bad amount"); if (amount < threshold_) return 0; return static_cast<long long>(amount * rate_);
}

std::string Tax::describe() const {
    return type_ + " [" + jurisdiction_ + "," + std::to_string(rate_ * 100) + "%]";
}

} // namespace ecommerce
