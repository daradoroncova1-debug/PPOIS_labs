#include "postal/Parcel.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

double Parcel::calculateVolume() const {
    return lengthCm_ * widthCm_ * heightCm_;
}

Money Parcel::calculatePostage() {
    long long base = 2000; long long volCharge = static_cast<long long>(calculateVolume() * 5); long long weightCharge = weight_.getGrams() * 2; long long total = base + volCharge + weightCharge; if (fragile_) total += 500; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

void Parcel::pack(StorageUnit& unit) {
    if (!unit.isAvailable()) throw PostalException("unit not available"); unit.store(this);
}

void Parcel::unpack() {
    contentsDescription_ = "unpacked:" + contentsDescription_;
}

std::string Parcel::describe() const {
    return "Parcel[" + std::to_string(lengthCm_) + "x" + std::to_string(widthCm_) + "x" + std::to_string(heightCm_) + "] " + getDescription();
}

} // namespace postal
