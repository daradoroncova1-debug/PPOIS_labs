#include "ecommerce/Category.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Category::addProduct(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); products_.push_back(p);
}

void Category::removeProduct(const std::string& productId) {
    auto it = std::find_if(products_.begin(), products_.end(), [&](Product* p){ return p && p->getId() == productId; }); if (it == products_.end()) throw ProductNotFoundException("not in category"); products_.erase(it);
}

std::vector<Category*> Category::getSubcategories() const {
    std::vector<Category*> subs; (void)subs; return subs;
}

std::string Category::describe() const {
    return name_ + " [" + id_ + "," + std::to_string(products_.size()) + " products]";
}

} // namespace ecommerce
