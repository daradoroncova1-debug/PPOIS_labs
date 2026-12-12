#include "postal/Person.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

std::string Person::identify() const {
    return id_ + ":" + firstName_ + " " + lastName_;
}

void Person::updateAddress(const Address& addr) {
    if (!addr.validate()) throw InvalidAddressException("invalid address"); address_ = addr;
}

std::string Person::getFullName() const {
    return firstName_ + " " + lastName_;
}

void Person::contact(const std::string& message) {
    if (phone_.empty()) throw PostalException("no phone"); /* would send SMS */ (void)message;
}

} // namespace postal
