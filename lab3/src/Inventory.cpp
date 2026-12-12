#include "ecommerce/Inventory.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Inventory::addItem(StockItem* it) {
    if (it == nullptr) throw ECommerceException("null item"); items_.push_back(it); totalItems_++; lastUpdated_ = std::time(nullptr);
}

void Inventory::removeItem(const std::string& productId) {
    auto it = std::find_if(items_.begin(), items_.end(), [&](StockItem* si){ return si && si->getProduct() && si->getProduct()->getId() == productId; }); if (it == items_.end()) throw ProductNotFoundException("not in inventory"); items_.erase(it); totalItems_--;
}

long long Inventory::checkAvailability(const std::string& productId) const {
    for (auto si : items_) if (si && si->getProduct() && si->getProduct()->getId() == productId) return si->getQuantity() - si->getReserved(); return 0;
}

void Inventory::restock(const std::string& productId, long long qty) {
    if (productId.empty()) throw ProductNotFoundException("empty id"); if (qty <= 0) throw ECommerceException("bad qty"); for (auto si : items_) if (si && si->getProduct() && si->getProduct()->getId() == productId) { si->setQuantity(si->getQuantity() + qty); si->setLastRestocked(std::time(nullptr)); return; } throw ProductNotFoundException("not in inventory");
}

std::string Inventory::describe() const {
    return warehouseId_ + " items=" + std::to_string(totalItems_);
}

} // namespace ecommerce
