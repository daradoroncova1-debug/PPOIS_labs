#ifndef ECOMMERCE_TICKET_H
#define ECOMMERCE_TICKET_H

#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class Customer;
    class CustomerServiceAgent;
} // namespace ecommerce


namespace ecommerce {

// Класс Ticket
class Ticket {
public:
    Ticket() = default;
    virtual ~Ticket() = default;
    void open();
    void respond(const std::string& message);
    void close();
    void escalate();
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::string& getSubject() const { return subject_; }
    std::string& getSubject() { return subject_; }
    void setSubject(const std::string& v) { subject_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const std::string& getPriority() const { return priority_; }
    std::string& getPriority() { return priority_; }
    void setPriority(const std::string& v) { priority_ = v; }
    CustomerServiceAgent* getAssignedTo() const { return assignedTo_; }
    void setAssignedTo(CustomerServiceAgent* v) { assignedTo_ = v; }
    const std::vector<std::string>& getMessages() const { return messages_; }
    std::vector<std::string>& getMessages() { return messages_; }
    void setMessages(const std::vector<std::string>& v) { messages_ = v; }
    const long long& getCreatedAt() const { return createdAt_; }
    long long& getCreatedAt() { return createdAt_; }
    void setCreatedAt(const long long& v) { createdAt_ = v; }

protected:
    std::string id_; // идентификатор
    Customer* customer_ = nullptr; // клиент
    std::string subject_; // тема
    std::string status_; // статус
    std::string priority_; // приоритет
    CustomerServiceAgent* assignedTo_ = nullptr; // исполнитель
    std::vector<std::string> messages_; // сообщения
    long long createdAt_ = 0; // создан
};

} // namespace ecommerce

#endif // ECOMMERCE_TICKET_H
