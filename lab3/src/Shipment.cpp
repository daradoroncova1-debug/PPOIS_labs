#include "ecommerce/Shipment.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Shipment::ship() {
    if (order_ == nullptr) throw ECommerceException("null order"); if (status_ != "created") throw ECommerceException("already shipped"); status_ = "shipped"; shippedAt_ = std::time(nullptr); trackingNumber_ = "TRK" + std::to_string(shippedAt_);
}

void Shipment::updateStatus(const std::string& newStatus) {
    if (newStatus.empty()) throw ECommerceException("empty status"); status_ = newStatus;
}

void Shipment::deliver() {
    if (status_ != "shipped" && status_ != "in-transit") throw ECommerceException("not in transit"); status_ = "delivered"; deliveredAt_ = std::time(nullptr);
}

void Shipment::markLost(const std::string& reason) {
    status_ = "lost:" + reason;
}

std::string Shipment::describe() const {
    return "Shipment[" + id_ + "," + carrier_ + "," + status_ + "]";
}

} // namespace ecommerce
