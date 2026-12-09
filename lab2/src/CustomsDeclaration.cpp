#include "postal/CustomsDeclaration.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void CustomsDeclaration::declare(const std::string& contents, long long value) {
    contents_ = contents; declaredValueMinor_ = value; if (value < 0) throw InvalidMailDataException("negative value");
}

long long CustomsDeclaration::applyTariff(double rate) {
    if (rate < 0 || rate > 1.0) throw PostalException("bad tariff rate"); tariff_ = rate; return static_cast<long long>(declaredValueMinor_ * rate);
}

bool CustomsDeclaration::validate() const {
    return !contents_.empty() && !originCountry_.empty() && !destinationCountry_.empty() && declaredValueMinor_ >= 0;
}

long long CustomsDeclaration::totalWithTariff() const {
    return declaredValueMinor_ + static_cast<long long>(declaredValueMinor_ * tariff_);
}

std::string CustomsDeclaration::describe() const {
    return contents_ + " " + std::to_string(declaredValueMinor_) + " " + originCountry_ + "->" + destinationCountry_;
}

} // namespace postal
