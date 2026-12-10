#include "ecommerce/Ticket.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Ticket::open() {
    if (customer_ == nullptr) throw UserNotFoundException("null customer"); if (subject_.empty()) throw ECommerceException("empty subject"); status_ = "open"; createdAt_ = std::time(nullptr); id_ = "TKT" + std::to_string(createdAt_);
}

void Ticket::respond(const std::string& message) {
    if (message.empty()) throw ECommerceException("empty message"); if (status_ == "closed") throw ECommerceException("ticket closed"); messages_.push_back(message);
}

void Ticket::close() {
    if (status_ == "closed") throw ECommerceException("already closed"); status_ = "closed";
}

void Ticket::escalate() {
    if (status_ != "open") throw ECommerceException("not open"); status_ = "escalated"; priority_ = "high";
}

std::string Ticket::describe() const {
    return id_ + " [" + subject_ + "," + status_ + "]";
}

} // namespace ecommerce
