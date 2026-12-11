#include "ecommerce/CustomerServiceAgent.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

Ticket* CustomerServiceAgent::openTicket(Customer* c, const std::string& subject) {
    if (c == nullptr) throw UserNotFoundException("null customer"); if (subject.empty()) throw ECommerceException("empty subject"); auto* t = new Ticket(); t->setCustomer(c); t->setSubject(subject); t->open(); activeTickets_.push_back(t); ticketsHandled_++; return t;
}

void CustomerServiceAgent::closeTicket(Ticket* t) {
    if (t == nullptr) throw ECommerceException("null ticket"); t->close();
}

void CustomerServiceAgent::escalateTicket(Ticket* t) {
    if (t == nullptr) throw ECommerceException("null ticket"); t->escalate();
}

void CustomerServiceAgent::respondToCustomer(Ticket* t, const std::string& message) {
    if (t == nullptr) throw ECommerceException("null ticket"); if (message.empty()) throw ECommerceException("empty message"); t->respond(message);
}

} // namespace ecommerce
