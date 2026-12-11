#include "ecommerce/Supplier.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

std::string Supplier::placeOrder(const std::string& productId, long long qty) {
    if (productId.empty()) throw ProductNotFoundException("empty id"); if (qty <= 0) throw ECommerceException("bad qty"); return "PO-" + productId + "-" + std::to_string(qty);
}

std::string Supplier::trackOrder(const std::string& orderId) const {
    if (orderId.empty()) throw ECommerceException("empty order id"); return "shipped in " + std::to_string(leadTimeDays_) + " days";
}

std::string Supplier::describe() const {
    return name_ + " [" + id_ + "] lead=" + std::to_string(leadTimeDays_) + "d";
}

} // namespace ecommerce
