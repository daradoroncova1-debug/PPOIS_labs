#include "postal/Letter.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money Letter::calculatePostage() {
    long long base = 500; long long perPage = 100; long long total = base + perPage * pageCount_; if (isAirmail_) total += 800; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

void Letter::fold() {
    pageCount_ = std::max(1, pageCount_);
}

void Letter::seal() {
    envelopeType_ = "sealed:" + envelopeType_;
}

bool Letter::validate() const {
    if (pageCount_ <= 0) return false; return MailItem::validate();
}

std::string Letter::describe() const {
    return "Letter[" + contentType_ + "," + std::to_string(pageCount_) + "p] " + getDescription();
}

} // namespace postal
