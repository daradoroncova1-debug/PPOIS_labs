#include "ecommerce/Money.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money Money::add(const Money& other) {
    if (currencyCode_ != other.currencyCode_) throw ECommerceException("currency mismatch"); return Money(amountMinor_ + other.amountMinor_, currencyCode_, precision_);
}

Money Money::subtract(const Money& other) {
    if (currencyCode_ != other.currencyCode_) throw ECommerceException("currency mismatch"); if (other.amountMinor_ > amountMinor_) throw ECommerceException("negative result"); return Money(amountMinor_ - other.amountMinor_, currencyCode_, precision_);
}

Money Money::convert(const std::string& targetCurrency, double rate) const {
    if (rate <= 0) throw ECommerceException("bad rate"); long long converted = static_cast<long long>(amountMinor_ * rate); return Money(converted, targetCurrency, precision_);
}

std::string Money::format() const {
    long long major = amountMinor_ / 100; long long minor = amountMinor_ % 100; char buf[64]; std::snprintf(buf, sizeof(buf), "%s %lld.%02lld", currencyCode_.c_str(), major, minor); return std::string(buf);
}

bool Money::isPositive() const {
    return amountMinor_ > 0;
}

} // namespace ecommerce
