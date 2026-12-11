#include "ecommerce/Currency.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money Currency::convert(const Money& amount, const Currency& target) const {
    if (exchangeRate_ <= 0 || target.exchangeRate_ <= 0) throw ECommerceException("bad rate"); double r = target.exchangeRate_ / exchangeRate_; return amount.convert(target.code_, r);
}

std::string Currency::format(long long amount) const {
    return symbol_ + std::to_string(amount / 100) + "." + std::to_string(amount % 100);
}

std::string Currency::describe() const {
    return code_ + " (" + symbol_ + ",rate=" + std::to_string(exchangeRate_) + ")";
}

} // namespace ecommerce
