#include "ecommerce/Warehouse.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Warehouse::receiveStock(const std::string& productId, long long qty) {
    if (inventory_ == nullptr) throw ECommerceException("no inventory"); inventory_->restock(productId, qty);
}

void Warehouse::shipOut(const std::string& productId, long long qty) {
    if (inventory_ == nullptr) throw ECommerceException("no inventory"); long long avail = inventory_->checkAvailability(productId); if (avail < qty) throw OutOfStockException("insufficient stock");
}

long long Warehouse::checkStock(const std::string& productId) const {
    if (inventory_ == nullptr) return 0; return inventory_->checkAvailability(productId);
}

std::string Warehouse::describe() const {
    return id_ + " cap=" + std::to_string(capacity_);
}

} // namespace ecommerce
