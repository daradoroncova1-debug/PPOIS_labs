#include "postal/Weight.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Weight Weight::add(const Weight& other) {
    return Weight(grams_ + other.grams_, unit_, tareWeight_ + other.tareWeight_);
}

double Weight::toKilograms() const {
    return grams_ / 1000.0;
}

double Weight::toPounds() const {
    return grams_ / 453.592;
}

bool Weight::isHeavy(long long thresholdGrams) const {
    return grams_ > thresholdGrams;
}

std::string Weight::category() const {
    if (grams_ < 100) return "light"; if (grams_ < 2000) return "standard"; if (grams_ < 10000) return "heavy"; return "oversized";
}

} // namespace postal
