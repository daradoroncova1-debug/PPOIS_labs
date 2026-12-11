#include "ecommerce/Rating.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Rating::update(int newScore) {
    if (newScore < 1 || newScore > 5) throw InvalidReviewException("bad score"); while (static_cast<int>(distribution_.size()) < 5) distribution_.push_back(0); distribution_[newScore - 1]++; totalVotes_++; double sum = 0; for (int i = 0; i < 5; ++i) sum += (i + 1) * distribution_[i]; averageScore_ = sum / totalVotes_; lastUpdated_ = std::time(nullptr);
}

double Rating::getAverage() const {
    return averageScore_;
}

std::string Rating::describe() const {
    return productId_ + " avg=" + std::to_string(averageScore_) + " votes=" + std::to_string(totalVotes_);
}

} // namespace ecommerce
