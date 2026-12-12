#ifndef ECOMMERCE_FEEDBACK_H
#define ECOMMERCE_FEEDBACK_H

#include <ctime>
#include <string>

namespace ecommerce {
    class Customer;
} // namespace ecommerce


namespace ecommerce {

// Класс Feedback
class Feedback {
public:
    Feedback() = default;
    virtual ~Feedback() = default;
    void submit();
    void respond(const std::string& message);
    void archive();
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::string& getMessage() const { return message_; }
    std::string& getMessage() { return message_; }
    void setMessage(const std::string& v) { message_ = v; }
    const int& getRating() const { return rating_; }
    int& getRating() { return rating_; }
    void setRating(const int& v) { rating_ = v; }
    const long long& getSubmittedAt() const { return submittedAt_; }
    long long& getSubmittedAt() { return submittedAt_; }
    void setSubmittedAt(const long long& v) { submittedAt_ = v; }
    const bool& getResponded() const { return responded_; }
    bool& getResponded() { return responded_; }
    void setResponded(const bool& v) { responded_ = v; }

protected:
    std::string id_; // идентификатор
    Customer* customer_ = nullptr; // клиент
    std::string message_; // текст отзыва
    int rating_ = 0; // оценка 1..5
    long long submittedAt_ = 0; // когда отправлен
    bool responded_ = false; // обработан
};

} // namespace ecommerce

#endif // ECOMMERCE_FEEDBACK_H
