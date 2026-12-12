#ifndef ECOMMERCE_INVOICE_H
#define ECOMMERCE_INVOICE_H

#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class Customer;
    class OrderItem;
} // namespace ecommerce


namespace ecommerce {

// Класс Invoice
class Invoice {
public:
    Invoice() = default;
    virtual ~Invoice() = default;
    void generate();
    long long calculateTax() const;
    void sendToCustomer();
    void markPaid();
    std::string describe() const;
    const std::string& getNumber() const { return number_; }
    std::string& getNumber() { return number_; }
    void setNumber(const std::string& v) { number_ = v; }
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::vector<OrderItem*>& getItems() const { return items_; }
    std::vector<OrderItem*>& getItems() { return items_; }
    void setItems(const std::vector<OrderItem*>& v) { items_ = v; }
    const long long& getTotalMinor() const { return totalMinor_; }
    long long& getTotalMinor() { return totalMinor_; }
    void setTotalMinor(const long long& v) { totalMinor_ = v; }
    const long long& getTaxAmountMinor() const { return taxAmountMinor_; }
    long long& getTaxAmountMinor() { return taxAmountMinor_; }
    void setTaxAmountMinor(const long long& v) { taxAmountMinor_ = v; }
    const long long& getIssueDate() const { return issueDate_; }
    long long& getIssueDate() { return issueDate_; }
    void setIssueDate(const long long& v) { issueDate_ = v; }
    const bool& getPaid() const { return paid_; }
    bool& getPaid() { return paid_; }
    void setPaid(const bool& v) { paid_ = v; }

protected:
    std::string number_; // номер счёта
    Customer* customer_ = nullptr; // клиент
    std::vector<OrderItem*> items_; // позиции
    long long totalMinor_ = 0; // итого
    long long taxAmountMinor_ = 0; // налог
    long long issueDate_ = 0; // дата выдачи
    bool paid_ = false; // оплачен
};

} // namespace ecommerce

#endif // ECOMMERCE_INVOICE_H
