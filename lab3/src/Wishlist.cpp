#include "ecommerce/Wishlist.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Wishlist::addItem(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); items_.push_back(p);
}

void Wishlist::removeItem(const std::string& productId) {
    auto it = std::find_if(items_.begin(), items_.end(), [&](Product* p){ return p && p->getId() == productId; }); if (it == items_.end()) throw ProductNotFoundException("not in wishlist"); items_.erase(it);
}

void Wishlist::moveToCart(const std::string& productId, Cart* cart) {
    if (cart == nullptr) throw ECommerceException("null cart"); auto it = std::find_if(items_.begin(), items_.end(), [&](Product* p){ return p && p->getId() == productId; }); if (it == items_.end()) throw ProductNotFoundException("not in wishlist"); cart->addItem(*it, 1); items_.erase(it);
}

std::string Wishlist::share() {
    shared_ = true; return "wishlist-" + (customer_ ? customer_->getId() : "anon");
}

std::string Wishlist::describe() const {
    return "Wishlist[" + std::to_string(items_.size()) + (shared_ ? ",shared" : "") + "]";
}

} // namespace ecommerce
