#include "ecommerce/PromoCode.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool PromoCode::validate(Customer* customer) const {
    if (customer == nullptr) throw InvalidCredentialsException("null customer"); if (discount_ == nullptr) throw InvalidCouponException("no discount"); if (firstOrderOnly_ && !customer->getOrderHistory().empty()) throw InvalidCouponException("first order only"); return true;
}

bool PromoCode::apply(Order* order) {
    if (order == nullptr) throw ECommerceException("null order"); if (discount_ == nullptr) throw InvalidCouponException("no discount"); usesToday_++; return true;
}

std::string PromoCode::describe() const {
    return code_ + " [cats=" + std::to_string(applicableCategories_.size()) + "]";
}

} // namespace ecommerce
