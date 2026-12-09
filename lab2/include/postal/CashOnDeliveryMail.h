#ifndef POSTAL_CASHONDELIVERYMAIL_H
#define POSTAL_CASHONDELIVERYMAIL_H

#include <string>

#include "postal/CashOnDelivery.h"
#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс CashOnDeliveryMail (наследник MailItem)
class CashOnDeliveryMail : public MailItem {
public:
    CashOnDeliveryMail() = default;
    virtual ~CashOnDeliveryMail() = default;
    Money calculatePostage() override;
    bool collectPayment();
    void releaseToRecipient(const std::string& recipientName);
    void refund();
    std::string describe() const;
    const CashOnDelivery& getCod() const { return cod_; }
    CashOnDelivery& getCod() { return cod_; }
    void setCod(const CashOnDelivery& v) { cod_ = v; }
    const std::string& getPaymentStatus() const { return paymentStatus_; }
    std::string& getPaymentStatus() { return paymentStatus_; }
    void setPaymentStatus(const std::string& v) { paymentStatus_ = v; }
    const bool& getHeldAtOffice() const { return heldAtOffice_; }
    bool& getHeldAtOffice() { return heldAtOffice_; }
    void setHeldAtOffice(const bool& v) { heldAtOffice_ = v; }
    const bool& getReleaseAuthorized() const { return releaseAuthorized_; }
    bool& getReleaseAuthorized() { return releaseAuthorized_; }
    void setReleaseAuthorized(const bool& v) { releaseAuthorized_ = v; }

protected:
    CashOnDelivery cod_; // наложенный платёж
    std::string paymentStatus_; // статус оплаты
    bool heldAtOffice_ = false; // удерживается в отделении
    bool releaseAuthorized_ = false; // разрешение на выдачу
};

} // namespace postal

#endif // POSTAL_CASHONDELIVERYMAIL_H
