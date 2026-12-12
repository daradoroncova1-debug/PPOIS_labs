#ifndef POSTAL_MAILBOX_H
#define POSTAL_MAILBOX_H

#include <ctime>
#include <string>
#include <vector>

namespace postal {
    class MailItem;
} // namespace postal

#include "postal/Address.h"

namespace postal {

// Класс Mailbox
class Mailbox {
public:
    Mailbox() = default;
    virtual ~Mailbox() = default;
    void depositMail(MailItem* item);
    std::vector<MailItem*> collectMail();
    bool isFull() const;
    void scheduleCollection();
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const Address& getLocation() const { return location_; }
    Address& getLocation() { return location_; }
    void setLocation(const Address& v) { location_ = v; }
    const long long& getCapacity() const { return capacity_; }
    long long& getCapacity() { return capacity_; }
    void setCapacity(const long long& v) { capacity_ = v; }
    const std::vector<MailItem*>& getCurrentLoad() const { return currentLoad_; }
    std::vector<MailItem*>& getCurrentLoad() { return currentLoad_; }
    void setCurrentLoad(const std::vector<MailItem*>& v) { currentLoad_ = v; }
    const long long& getLastCollectionTime() const { return lastCollectionTime_; }
    long long& getLastCollectionTime() { return lastCollectionTime_; }
    void setLastCollectionTime(const long long& v) { lastCollectionTime_ = v; }

protected:
    std::string code_; // код ящика
    Address location_; // адрес
    long long capacity_ = 0; // вместимость
    std::vector<MailItem*> currentLoad_; // текущая загрузка
    long long lastCollectionTime_ = 0; // последняя выемка
};

} // namespace postal

#endif // POSTAL_MAILBOX_H
