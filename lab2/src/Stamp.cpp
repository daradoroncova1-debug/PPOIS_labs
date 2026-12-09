#include "postal/Stamp.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

bool Stamp::apply(long long requiredAmount) {
    if (denominationMinor_ < requiredAmount) throw InsufficientPostageException("stamp denomination too small"); return true;
}

bool Stamp::isValid() const {
    return denominationMinor_ > 0 && issueYear_ > 1800 && !serialNumber_.empty();
}

long long Stamp::calculateTotal(const std::vector<Stamp*>& stamps) {
    long long sum = 0; for (auto s : stamps) sum += s->denominationMinor_; return sum;
}

std::string Stamp::describe() const {
    return std::to_string(denominationMinor_) + " " + series_ + " " + std::to_string(issueYear_);
}

void Stamp::cancel() {
    serialNumber_ = "CANCELLED:" + serialNumber_;
}

} // namespace postal
