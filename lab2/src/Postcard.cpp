#include "postal/Postcard.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money Postcard::calculatePostage() {
    long long base = 400; return Money(base, postage_.getAmount().getCurrencyCode(), 2);
}

void Postcard::applyStamp(Stamp& stamp) {
    if (!stamp.isValid()) throw PostalException("invalid stamp"); stamp.apply(400); hasStamp_ = true;
}

std::string Postcard::describe() const {
    return "Postcard[" + size_ + "] " + getDescription();
}

std::string Postcard::formatMessage() const {
    return message_.substr(0, 200);
}

} // namespace postal
