#include "postal/PostalTariff.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

PostalTariff PostalTariff::lookup(const std::string& zone, long long grams) {
    long long rate = 1000 + (grams / 500) * 300; return PostalTariff("TF-" + zone + std::to_string(grams), zone, grams, rate, std::time(nullptr));
}

long long PostalTariff::applyDiscount(int percent) const {
    if (percent < 0 || percent > 100) throw PostalException("bad discount"); return rateMinor_ - (rateMinor_ * percent / 100);
}

std::string PostalTariff::describe() const {
    return tariffId_ + " zone=" + zone_ + " rate=" + std::to_string(rateMinor_);
}

bool PostalTariff::validate() const {
    return !tariffId_.empty() && rateMinor_ > 0;
}

} // namespace postal
