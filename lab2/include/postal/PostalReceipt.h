#ifndef POSTAL_POSTALRECEIPT_H
#define POSTAL_POSTALRECEIPT_H

#include <ctime>
#include <string>

namespace postal {
    class MailItem;
    class Sender;
} // namespace postal


namespace postal {

// Класс PostalReceipt
class PostalReceipt {
public:
    PostalReceipt() = default;
    explicit PostalReceipt(const std::string& num, Sender* to, long long amount, long long date, MailItem* item) : receiptNumber_(num), issuedTo_(to), amountMinor_(amount), issueDate_(date), forItem_(item) {}
    virtual ~PostalReceipt() = default;
    void issue();
    PostalReceipt* duplicate();
    std::string describe() const;
    void archive();
    const std::string& getReceiptNumber() const { return receiptNumber_; }
    std::string& getReceiptNumber() { return receiptNumber_; }
    void setReceiptNumber(const std::string& v) { receiptNumber_ = v; }
    Sender* getIssuedTo() const { return issuedTo_; }
    void setIssuedTo(Sender* v) { issuedTo_ = v; }
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const long long& getIssueDate() const { return issueDate_; }
    long long& getIssueDate() { return issueDate_; }
    void setIssueDate(const long long& v) { issueDate_ = v; }
    MailItem* getForItem() const { return forItem_; }
    void setForItem(MailItem* v) { forItem_ = v; }

protected:
    std::string receiptNumber_; // номер квитанции
    Sender* issuedTo_ = nullptr; // кому выдана
    long long amountMinor_ = 0; // сумма
    long long issueDate_ = 0; // дата
    MailItem* forItem_ = nullptr; // за отправление
};

} // namespace postal

#endif // POSTAL_POSTALRECEIPT_H
