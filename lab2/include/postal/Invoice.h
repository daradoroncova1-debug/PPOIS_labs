#ifndef POSTAL_INVOICE_H
#define POSTAL_INVOICE_H

#include <ctime>
#include <string>
#include <utility>
#include <vector>

namespace postal {
    class Payment;
    class Sender;
} // namespace postal


namespace postal {

// Класс Invoice
class Invoice {
public:
    Invoice() = default;
    virtual ~Invoice() = default;
    void addItem(const std::string& desc, long long amount);
    long long calculateTotal() const;
    void issue();
    void pay(Payment& p);
    std::string describe() const;
    const std::string& getInvoiceNumber() const { return invoiceNumber_; }
    std::string& getInvoiceNumber() { return invoiceNumber_; }
    void setInvoiceNumber(const std::string& v) { invoiceNumber_ = v; }
    Sender* getIssuedTo() const { return issuedTo_; }
    void setIssuedTo(Sender* v) { issuedTo_ = v; }
    const std::vector<std::pair<std::string, long long>>& getItems() const { return items_; }
    std::vector<std::pair<std::string, long long>>& getItems() { return items_; }
    void setItems(const std::vector<std::pair<std::string, long long>>& v) { items_ = v; }
    const long long& getTotalMinor() const { return totalMinor_; }
    long long& getTotalMinor() { return totalMinor_; }
    void setTotalMinor(const long long& v) { totalMinor_ = v; }
    const long long& getIssueDate() const { return issueDate_; }
    long long& getIssueDate() { return issueDate_; }
    void setIssueDate(const long long& v) { issueDate_ = v; }

protected:
    std::string invoiceNumber_; // номер счёта
    Sender* issuedTo_ = nullptr; // кому
    std::vector<std::pair<std::string, long long>> items_; // позиции
    long long totalMinor_ = 0; // итого
    long long issueDate_ = 0; // дата
};

} // namespace postal

#endif // POSTAL_INVOICE_H
