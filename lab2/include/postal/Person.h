#ifndef POSTAL_PERSON_H
#define POSTAL_PERSON_H

#include <string>

#include "postal/Address.h"

namespace postal {

// Класс Person — АБСТРАКТНЫЙ
class Person {
public:
    Person() = default;
    virtual ~Person() = default;
    std::string identify() const;
    void updateAddress(const Address& addr);
    std::string getFullName() const;
    void contact(const std::string& message);
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getFirstName() const { return firstName_; }
    std::string& getFirstName() { return firstName_; }
    void setFirstName(const std::string& v) { firstName_ = v; }
    const std::string& getLastName() const { return lastName_; }
    std::string& getLastName() { return lastName_; }
    void setLastName(const std::string& v) { lastName_ = v; }
    const Address& getAddress() const { return address_; }
    Address& getAddress() { return address_; }
    void setAddress(const Address& v) { address_ = v; }
    const std::string& getPhone() const { return phone_; }
    std::string& getPhone() { return phone_; }
    void setPhone(const std::string& v) { phone_ = v; }

protected:
    std::string id_; // идентификатор
    std::string firstName_; // имя
    std::string lastName_; // фамилия
    Address address_; // адрес
    std::string phone_; // телефон
};

} // namespace postal

#endif // POSTAL_PERSON_H
