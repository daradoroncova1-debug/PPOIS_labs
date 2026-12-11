#include "ecommerce/Pickup.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

long long Pickup::calculateRate(long long weight) const {
    (void)weight; return 0;
}

bool Pickup::schedulePickup(long long slot) {
    if (slot <= 0) throw ECommerceException("bad slot"); readyAt_ = slot; return true;
}

std::string Pickup::describe() const {
    return "Pickup[" + storeLocation_.format() + "]";
}

} // namespace ecommerce
