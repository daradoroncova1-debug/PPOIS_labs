#ifndef POSTAL_POSTOFFICE_H
#define POSTAL_POSTOFFICE_H

#include <string>
#include <vector>

namespace postal {
    class CashOnDeliveryMail;
    class MailItem;
    class Person;
    class Postman;
    class Sender;
} // namespace postal

#include "postal/Address.h"
#include "postal/Mailbox.h"
#include "postal/Stamp.h"

namespace postal {

// Класс PostOffice
class PostOffice {
public:
    PostOffice() = default;
    explicit PostOffice(const std::string& code, const Address& address, const std::vector<Person*>& staff, const std::vector<Mailbox>& mailboxes, const std::vector<Stamp>& stamps, bool isOpen, const std::string& region) : code_(code), address_(address), staff_(staff), mailboxes_(mailboxes), stampInventory_(stamps), isOpen_(isOpen), region_(region) {}
    virtual ~PostOffice() = default;
    void acceptMail(MailItem* item);
    Stamp issueStamps(long long denominationMinor, int qty);
    void processCashOnDelivery(CashOnDeliveryMail* mail);
    void open();
    void close();
    void registerSender(Sender* s);
    void assignPostman(MailItem* item, Postman* p);
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const Address& getAddress() const { return address_; }
    Address& getAddress() { return address_; }
    void setAddress(const Address& v) { address_ = v; }
    const std::vector<Person*>& getStaff() const { return staff_; }
    std::vector<Person*>& getStaff() { return staff_; }
    void setStaff(const std::vector<Person*>& v) { staff_ = v; }
    const std::vector<Mailbox>& getMailboxes() const { return mailboxes_; }
    std::vector<Mailbox>& getMailboxes() { return mailboxes_; }
    void setMailboxes(const std::vector<Mailbox>& v) { mailboxes_ = v; }
    const std::vector<Stamp>& getStampInventory() const { return stampInventory_; }
    std::vector<Stamp>& getStampInventory() { return stampInventory_; }
    void setStampInventory(const std::vector<Stamp>& v) { stampInventory_ = v; }
    const bool& getIsOpen() const { return isOpen_; }
    bool& getIsOpen() { return isOpen_; }
    void setIsOpen(const bool& v) { isOpen_ = v; }
    const std::string& getRegion() const { return region_; }
    std::string& getRegion() { return region_; }
    void setRegion(const std::string& v) { region_ = v; }

protected:
    std::string code_; // код отделения
    Address address_; // адрес
    std::vector<Person*> staff_; // сотрудники
    std::vector<Mailbox> mailboxes_; // ящики
    std::vector<Stamp> stampInventory_; // марки
    bool isOpen_ = false; // открыто
    std::string region_; // регион
};

} // namespace postal

#endif // POSTAL_POSTOFFICE_H
