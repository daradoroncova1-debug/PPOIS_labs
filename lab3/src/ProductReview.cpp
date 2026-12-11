#include "ecommerce/ProductReview.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void ProductReview::edit(const std::string& newComment) {
    if (newComment.empty()) throw InvalidReviewException("empty comment"); comment_ = newComment;
}

void ProductReview::markHelpful() {
    helpfulCount_++;
}

std::string ProductReview::describe() const {
    return id_ + " [" + std::to_string(rating_) + "/5] " + comment_;
}

} // namespace ecommerce
