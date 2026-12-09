#include "postal/PostalRegion.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void PostalRegion::addOffice(PostOffice* office) {
    if (office == nullptr) throw PostalException("null office"); offices_.push_back(office);
}

PostOffice* PostalRegion::getOffice(const std::string& code) const {
    for (auto o : offices_) if (o->getCode() == code) return o; return nullptr;
}

std::string PostalRegion::calculateStats() const {
    return regionCode_ + ": offices=" + std::to_string(offices_.size()) + "; pop=" + std::to_string(population_);
}

std::string PostalRegion::describe() const {
    return name_ + " [" + regionCode_ + "]";
}

long long PostalRegion::totalOffices() const {
    return offices_.size();
}

} // namespace postal
