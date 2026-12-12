#include "ecommerce/Seller.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Seller::addProduct(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); products_.push_back(p);
}

void Seller::updateProduct(const std::string& productId, Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); for (auto& it : products_) if (it && it->getId() == productId) { it = p; return; } throw ProductNotFoundException("not found");
}

void Seller::removeProduct(const std::string& productId) {
    auto it = std::find_if(products_.begin(), products_.end(), [&](Product* p){ return p && p->getId() == productId; }); if (it == products_.end()) throw ProductNotFoundException("not found"); products_.erase(it);
}

long long Seller::calculateRevenue() const {
    return totalSales_;
}

void Seller::respondToReview(const std::string& reviewId, const std::string& message) {
    if (reviewId.empty() || message.empty()) throw InvalidReviewException("empty review or message"); (void)reviewId; (void)message;
}

} // namespace ecommerce
