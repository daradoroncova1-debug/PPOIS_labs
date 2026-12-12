#include "ecommerce/DeliveryAgent.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void DeliveryAgent::pickupShipment(Shipment* s) {
    if (s == nullptr) throw ECommerceException("null shipment"); assignedShipments_.push_back(s);
}

void DeliveryAgent::deliver(Shipment* s) {
    if (s == nullptr) throw ECommerceException("null shipment"); s->deliver();
}

void DeliveryAgent::markFailed(Shipment* s, const std::string& reason) {
    if (s == nullptr) throw ECommerceException("null shipment"); s->updateStatus("failed:" + reason);
}

void DeliveryAgent::updateLocation(const GPSPosition& loc) {
    if (!loc.isValid()) throw ECommerceException("bad location"); currentLocation_ = loc;
}

} // namespace ecommerce
