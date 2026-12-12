#include "ecommerce/BundledProduct.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Money BundledProduct::calculateFinalPrice() {
    long long total = calculateBundlePrice(); return Money(total, price_.getCurrencyCode(), price_.getPrecision());
}

long long BundledProduct::calculateBundlePrice() const {
    long long sum = 0; for (auto p : items_) { if (p == nullptr) continue; sum += p->getPrice().getAmountMinor(); } long long disc = sum * bundleDiscountPercent_ / 100; return sum - disc;
}

void BundledProduct::addItem(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null item"); items_.push_back(p);
}

std::string BundledProduct::describe() const {
    return "Bundle[" + bundleName_ + "," + std::to_string(items_.size()) + " items]";
}

bool BundledProduct::validate() const {
    if (items_.empty()) return false; return Product::validate();
}

} // namespace ecommerce
