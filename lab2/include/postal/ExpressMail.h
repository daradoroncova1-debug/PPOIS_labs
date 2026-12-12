#ifndef POSTAL_EXPRESSMAIL_H
#define POSTAL_EXPRESSMAIL_H

#include <ctime>
#include <string>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс ExpressMail (наследник MailItem)
class ExpressMail : public MailItem {
public:
    ExpressMail() = default;
    virtual ~ExpressMail() = default;
    Money calculatePostage() override;
    long long calculateExpressFee();
    bool isOverdue() const;
    void expedite();
    std::string describe() const;
    const long long& getDeliveryDeadline() const { return deliveryDeadline_; }
    long long& getDeliveryDeadline() { return deliveryDeadline_; }
    void setDeliveryDeadline(const long long& v) { deliveryDeadline_ = v; }
    const long long& getExpressFeeMinor() const { return expressFeeMinor_; }
    long long& getExpressFeeMinor() { return expressFeeMinor_; }
    void setExpressFeeMinor(const long long& v) { expressFeeMinor_ = v; }
    const bool& getExpedited() const { return expedited_; }
    bool& getExpedited() { return expedited_; }
    void setExpedited(const bool& v) { expedited_ = v; }

protected:
    long long deliveryDeadline_ = 0; // срок доставки
    long long expressFeeMinor_ = 0; // экспресс-сбор
    bool expedited_ = false; // ускорено
};

} // namespace postal

#endif // POSTAL_EXPRESSMAIL_H
