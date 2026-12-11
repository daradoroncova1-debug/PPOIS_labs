#include "ecommerce/FAQ.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void FAQ::update(const std::string& question, const std::string& answer) {
    if (question.empty() || answer.empty()) throw ECommerceException("empty question or answer"); question_ = question; answer_ = answer; lastUpdated_ = std::time(nullptr);
}

void FAQ::markHelpful() {
    helpfulCount_++;
}

std::string FAQ::describe() const {
    return "Q: " + question_ + " [helpful=" + std::to_string(helpfulCount_) + "]";
}

} // namespace ecommerce
