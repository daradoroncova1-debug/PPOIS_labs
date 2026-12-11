#ifndef ECOMMERCE_CUSTOMERSERVICEAGENT_H
#define ECOMMERCE_CUSTOMERSERVICEAGENT_H

#include <string>
#include <vector>

namespace ecommerce {
    class Customer;
} // namespace ecommerce

#include "ecommerce/Ticket.h"
#include "ecommerce/User.h"

namespace ecommerce {

// Класс CustomerServiceAgent (наследник User)
class CustomerServiceAgent : public User {
public:
    CustomerServiceAgent() = default;
    virtual ~CustomerServiceAgent() = default;
    Ticket* openTicket(Customer* c, const std::string& subject);
    void closeTicket(Ticket* t);
    void escalateTicket(Ticket* t);
    void respondToCustomer(Ticket* t, const std::string& message);
    const long long& getTicketsHandled() const { return ticketsHandled_; }
    long long& getTicketsHandled() { return ticketsHandled_; }
    void setTicketsHandled(const long long& v) { ticketsHandled_ = v; }
    const double& getSatisfactionRating() const { return satisfactionRating_; }
    double& getSatisfactionRating() { return satisfactionRating_; }
    void setSatisfactionRating(const double& v) { satisfactionRating_ = v; }
    const std::vector<Ticket*>& getActiveTickets() const { return activeTickets_; }
    std::vector<Ticket*>& getActiveTickets() { return activeTickets_; }
    void setActiveTickets(const std::vector<Ticket*>& v) { activeTickets_ = v; }

protected:
    long long ticketsHandled_ = 0; // обработано тикетов
    double satisfactionRating_ = 0.0; // рейтинг удовлетворённости
    std::vector<Ticket*> activeTickets_; // активные тикеты
};

} // namespace ecommerce

#endif // ECOMMERCE_CUSTOMERSERVICEAGENT_H
