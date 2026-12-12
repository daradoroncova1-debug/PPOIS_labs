#ifndef POSTAL_MAILITEM_H
#define POSTAL_MAILITEM_H

#include <ctime>
#include <string>

namespace postal {
    class Recipient;
    class Sender;
} // namespace postal

#include "postal/Address.h"
#include "postal/DeliveryStatus.h"
#include "postal/Money.h"
#include "postal/Postage.h"
#include "postal/TrackingNumber.h"
#include "postal/Weight.h"

namespace postal {

// Класс MailItem — АБСТРАКТНЫЙ
class MailItem {
public:
    MailItem() = default;
    virtual ~MailItem() = default;
    virtual Money calculatePostage() = 0;
    void assignTrackingNumber(const TrackingNumber& tn);
    void updateStatus(const std::string& newStatus);
    bool deliver();
    void returnToSender();
    bool isDeliverable() const;
    long long getETA() const;
    virtual std::string getDescription() const;
    void archive();
    virtual bool validate() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Sender* getSender() const { return sender_; }
    void setSender(Sender* v) { sender_ = v; }
    Recipient* getRecipient() const { return recipient_; }
    void setRecipient(Recipient* v) { recipient_ = v; }
    const Address& getSenderAddress() const { return senderAddress_; }
    Address& getSenderAddress() { return senderAddress_; }
    void setSenderAddress(const Address& v) { senderAddress_ = v; }
    const Address& getRecipientAddress() const { return recipientAddress_; }
    Address& getRecipientAddress() { return recipientAddress_; }
    void setRecipientAddress(const Address& v) { recipientAddress_ = v; }
    const Weight& getWeight() const { return weight_; }
    Weight& getWeight() { return weight_; }
    void setWeight(const Weight& v) { weight_ = v; }
    const Postage& getPostage() const { return postage_; }
    Postage& getPostage() { return postage_; }
    void setPostage(const Postage& v) { postage_ = v; }
    const TrackingNumber& getTrackingNumber() const { return trackingNumber_; }
    TrackingNumber& getTrackingNumber() { return trackingNumber_; }
    void setTrackingNumber(const TrackingNumber& v) { trackingNumber_ = v; }
    const DeliveryStatus& getStatus() const { return status_; }
    DeliveryStatus& getStatus() { return status_; }
    void setStatus(const DeliveryStatus& v) { status_ = v; }
    const long long& getDispatchedAt() const { return dispatchedAt_; }
    long long& getDispatchedAt() { return dispatchedAt_; }
    void setDispatchedAt(const long long& v) { dispatchedAt_ = v; }
    const long long& getDeliveredAt() const { return deliveredAt_; }
    long long& getDeliveredAt() { return deliveredAt_; }
    void setDeliveredAt(const long long& v) { deliveredAt_ = v; }
    const long long& getInsuredValueMinor() const { return insuredValueMinor_; }
    long long& getInsuredValueMinor() { return insuredValueMinor_; }
    void setInsuredValueMinor(const long long& v) { insuredValueMinor_ = v; }
    const int& getPriority() const { return priority_; }
    int& getPriority() { return priority_; }
    void setPriority(const int& v) { priority_ = v; }

protected:
    std::string id_; // идентификатор
    Sender* sender_ = nullptr; // отправитель
    Recipient* recipient_ = nullptr; // получатель
    Address senderAddress_; // адрес отправителя
    Address recipientAddress_; // адрес получателя
    Weight weight_; // вес
    Postage postage_; // почтовая оплата
    TrackingNumber trackingNumber_; // трек-номер
    DeliveryStatus status_; // статус
    long long dispatchedAt_ = 0; // дата отправки
    long long deliveredAt_ = 0; // дата доставки
    long long insuredValueMinor_ = 0; // страховка
    int priority_ = 0; // приоритет (1-5)
};

} // namespace postal

#endif // POSTAL_MAILITEM_H
