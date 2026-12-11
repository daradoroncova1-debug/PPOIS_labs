#include "ecommerce/Catalog.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Catalog::addCategory(Category* c) {
    if (c == nullptr) throw ECommerceException("null category"); categories_.push_back(c);
}

void Catalog::removeCategory(const std::string& catId) {
    auto it = std::find_if(categories_.begin(), categories_.end(), [&](Category* c){ return c != nullptr && c->getId() == catId; }); if (it == categories_.end()) throw ECommerceException("category not found"); categories_.erase(it);
}

std::vector<Product*> Catalog::listProducts() const {
    std::vector<Product*> out; for (auto c : categories_) { if (!c) continue; auto ps = c->getProducts(); out.insert(out.end(), ps.begin(), ps.end()); } return out;
}

std::string Catalog::describe() const {
    return name_ + " [" + std::to_string(categories_.size()) + " categories]";
}

} // namespace ecommerce
