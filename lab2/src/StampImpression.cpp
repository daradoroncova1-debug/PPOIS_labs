#include "postal/StampImpression.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void StampImpression::imprint() {
    if (stamp_ == nullptr) throw PostalException("null stamp"); date_ = std::time(nullptr); impressionId_ = "IMP" + std::to_string(date_);
}

bool StampImpression::verify() const {
    return stamp_ != nullptr && !impressionId_.empty();
}

void StampImpression::cancel() {
    cancelled_ = true; if (stamp_) stamp_->cancel();
}

std::string StampImpression::describe() const {
    return impressionId_ + (cancelled_ ? " [cancelled]" : "");
}

} // namespace postal
