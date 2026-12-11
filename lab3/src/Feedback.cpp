#include "ecommerce/Feedback.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Feedback::submit() {
    if (customer_ == nullptr) throw UserNotFoundException("null customer"); if (message_.empty()) throw ECommerceException("empty message"); if (rating_ < 1 || rating_ > 5) throw InvalidReviewException("bad rating"); submittedAt_ = std::time(nullptr); id_ = "FB" + std::to_string(submittedAt_);
}

void Feedback::respond(const std::string& message) {
    if (message.empty()) throw ECommerceException("empty response"); responded_ = true;
}

void Feedback::archive() {
    responded_ = true;
}

std::string Feedback::describe() const {
    return id_ + " [" + std::to_string(rating_) + "/5]";
}

} // namespace ecommerce
