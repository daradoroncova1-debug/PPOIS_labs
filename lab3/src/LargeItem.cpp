#include "ecommerce/LargeItem.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money LargeItem::calculateFinalPrice() {
    long long base = price_.getAmountMinor(); long long team = deliveryRequiresTeam_ ? 3000 : 0; long long inst = calculateInstallationFee(); return Money(base + team + inst + deliveryFee_, price_.getCurrencyCode(), price_.getPrecision());
}

bool LargeItem::scheduleDelivery(long long slot) {
    if (slot <= 0) throw ECommerceException("bad slot"); return true;
}

long long LargeItem::calculateInstallationFee() const {
    return installationIncluded_ ? 5000 : 0;
}

std::string LargeItem::describe() const {
    return "Large[" + name_ + "," + weightClass_ + "]";
}

} // namespace ecommerce
