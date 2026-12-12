#ifndef POSTAL_RECIPIENT_H
#define POSTAL_RECIPIENT_H

#include <string>
#include <vector>

namespace postal {
    class MailItem;
    class Sender;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс Recipient (наследник Person)
class Recipient : public Person {
public:
    Recipient() = default;
    virtual ~Recipient() = default;
    void receiveMail(MailItem* item);
    void signFor(MailItem* item);
    void refuse(MailItem* item);
    void notify(Sender* s);
    std::vector<MailItem*> listReceived() const;
    const std::string& getMailbox() const { return mailbox_; }
    std::string& getMailbox() { return mailbox_; }
    void setMailbox(const std::string& v) { mailbox_ = v; }
    const std::vector<MailItem*>& getReceivedItems() const { return receivedItems_; }
    std::vector<MailItem*>& getReceivedItems() { return receivedItems_; }
    void setReceivedItems(const std::vector<MailItem*>& v) { receivedItems_ = v; }
    const bool& getNotificationsEnabled() const { return notificationsEnabled_; }
    bool& getNotificationsEnabled() { return notificationsEnabled_; }
    void setNotificationsEnabled(const bool& v) { notificationsEnabled_ = v; }

protected:
    std::string mailbox_; // почтовый ящик
    std::vector<MailItem*> receivedItems_; // полученные письма
    bool notificationsEnabled_ = false; // уведомления включены
};

} // namespace postal

#endif // POSTAL_RECIPIENT_H
