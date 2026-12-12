#ifndef POSTAL_DELIVERYRECORD_H
#define POSTAL_DELIVERYRECORD_H

#include <string>

namespace postal {
    class MailItem;
    class Recipient;
} // namespace postal


namespace postal {

// Класс DeliveryRecord
class DeliveryRecord {
public:
    DeliveryRecord() = default;
    virtual ~DeliveryRecord() = default;
    void archive();
    DeliveryRecord* retrieve(const std::string& id);
    bool validate() const;
    std::string format() const;
    MailItem* getMailItem() const { return mailItem_; }
    void setMailItem(MailItem* v) { mailItem_ = v; }
    Recipient* getRecipient() const { return recipient_; }
    void setRecipient(Recipient* v) { recipient_ = v; }
    const long long& getDeliveredAt() const { return deliveredAt_; }
    long long& getDeliveredAt() { return deliveredAt_; }
    void setDeliveredAt(const long long& v) { deliveredAt_ = v; }
    const std::string& getSignature() const { return signature_; }
    std::string& getSignature() { return signature_; }
    void setSignature(const std::string& v) { signature_ = v; }
    const std::string& getPostmanId() const { return postmanId_; }
    std::string& getPostmanId() { return postmanId_; }
    void setPostmanId(const std::string& v) { postmanId_ = v; }

protected:
    MailItem* mailItem_ = nullptr; // отправление
    Recipient* recipient_ = nullptr; // получатель
    long long deliveredAt_ = 0; // когда
    std::string signature_; // подпись
    std::string postmanId_; // почтальон
};

} // namespace postal

#endif // POSTAL_DELIVERYRECORD_H
