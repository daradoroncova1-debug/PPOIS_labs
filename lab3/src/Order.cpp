#include "ecommerce/Order.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Order::confirm() {
    if (status_ != "created" && status_ != "pending") throw ECommerceException("cannot confirm"); if (!shippingAddress_.validate()) throw InvalidAddressException("bad shipping address"); status_ = "confirmed"; placedAt_ = std::time(nullptr);
}

void Order::cancel() {
    if (status_ == "shipped" || status_ == "delivered") throw ECommerceException("cannot cancel shipped order"); status_ = "cancelled";
}

void Order::ship(Shipment* s) {
    if (status_ != "confirmed") throw ECommerceException("order not confirmed"); status_ = "shipped"; shippedAt_ = std::time(nullptr); (void)s;
}

void Order::deliver() {
    if (status_ != "shipped") throw ECommerceException("order not shipped"); status_ = "delivered"; deliveredAt_ = std::time(nullptr);
}

ReturnRequest* Order::requestReturn(const std::vector<OrderItem*>& items) {
    if (items.empty()) throw ECommerceException("no items to return"); if (status_ != "delivered") throw ECommerceException("cannot return non-delivered"); auto* r = new ReturnRequest(); r->setOrder(this); r->setItems(items); r->setStatus("requested"); r->submit(); return r;
}

std::string Order::track() const {
    return id_ + ": " + status_;
}

std::string Order::describe() const {
    return "Order[" + id_ + "," + status_ + "," + totalAmount_.format() + "]";
}

} // namespace ecommerce
