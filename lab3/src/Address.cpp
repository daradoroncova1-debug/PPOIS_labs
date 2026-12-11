#include "ecommerce/Address.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

std::string Address::format() const {
    return country_ + ", " + region_ + ", " + city_ + ", " + street_ + " " + houseNumber_ + (apartmentNumber_.empty() ? "" : "-" + apartmentNumber_) + ", " + zipCode_.format();
}

bool Address::validate() const {
    if (country_.empty() || city_.empty() || street_.empty()) return false; return zipCode_.validate();
}

bool Address::isInternational(const Address& other) const {
    return country_ != other.country_;
}

std::string Address::toString() const {
    return format();
}

bool Address::updateField(const std::string& field, const std::string& value) {
    if (field == "city") city_ = value; else if (field == "street") street_ = value; else if (field == "house") houseNumber_ = value; else if (field == "apartment") apartmentNumber_ = value; else return false; return true;
}

} // namespace ecommerce
