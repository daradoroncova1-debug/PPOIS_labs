#ifndef POSTAL_SENDER_H
#define POSTAL_SENDER_H

#include <ctime>
#include <string>
#include <vector>

namespace postal {
    class MailItem;
    class TrackingNumber;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс Sender (наследник Person)
class Sender : public Person {
public:
    Sender() = default;
    virtual ~Sender() = default;
    void sendMail(MailItem* item);
    std::string trackMail(const TrackingNumber& tn) const;
    void requestReturn(MailItem* item);
    void payPostage(long long amountMinor);
    void registerAccount();
    const std::string& getAccountNumber() const { return accountNumber_; }
    std::string& getAccountNumber() { return accountNumber_; }
    void setAccountNumber(const std::string& v) { accountNumber_ = v; }
    const long long& getRegisteredAt() const { return registeredAt_; }
    long long& getRegisteredAt() { return registeredAt_; }
    void setRegisteredAt(const long long& v) { registeredAt_ = v; }
    const std::vector<MailItem*>& getSentItems() const { return sentItems_; }
    std::vector<MailItem*>& getSentItems() { return sentItems_; }
    void setSentItems(const std::vector<MailItem*>& v) { sentItems_ = v; }
    const long long& getCreditBalanceMinor() const { return creditBalanceMinor_; }
    long long& getCreditBalanceMinor() { return creditBalanceMinor_; }
    void setCreditBalanceMinor(const long long& v) { creditBalanceMinor_ = v; }

protected:
    std::string accountNumber_; // номер аккаунта
    long long registeredAt_ = 0; // дата регистрации
    std::vector<MailItem*> sentItems_; // отправленные письма
    long long creditBalanceMinor_ = 0; // кредитовый баланс
};

} // namespace postal

#endif // POSTAL_SENDER_H
