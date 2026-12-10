#include "ecommerce/WarehouseStaff.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void WarehouseStaff::pickOrder(Order* o) {
    if (o == nullptr) throw ECommerceException("null order"); itemsProcessed_++;
}

void WarehouseStaff::packOrder(Order* o) {
    if (o == nullptr) throw ECommerceException("null order"); itemsProcessed_++;
}

void WarehouseStaff::markShipped(Order* o) {
    if (o == nullptr) throw ECommerceException("null order"); o->ship(nullptr);
}

void WarehouseStaff::restockItem(const std::string& productId, long long qty) {
    if (productId.empty()) throw ProductNotFoundException("empty id"); if (qty <= 0) throw ECommerceException("bad qty"); itemsProcessed_ += qty;
}

} // namespace ecommerce
