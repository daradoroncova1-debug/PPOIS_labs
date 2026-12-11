#ifndef ECOMMERCE_USER_H
#define ECOMMERCE_USER_H

#include <string>

#include "ecommerce/Address.h"

namespace ecommerce {

// Класс User — АБСТРАКТНЫЙ
class User {
public:
    User() = default;
    virtual ~User() = default;
    bool authenticate(const std::string& password) const;
    void changePassword(const std::string& oldPwd, const std::string& newPwd);
    void updateProfile(const Address& a);
    void deactivate();
    std::string getFullName() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getEmail() const { return email_; }
    std::string& getEmail() { return email_; }
    void setEmail(const std::string& v) { email_ = v; }
    const std::string& getPasswordHash() const { return passwordHash_; }
    std::string& getPasswordHash() { return passwordHash_; }
    void setPasswordHash(const std::string& v) { passwordHash_ = v; }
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
    const long long& getCreatedAt() const { return createdAt_; }
    long long& getCreatedAt() { return createdAt_; }
    void setCreatedAt(const long long& v) { createdAt_ = v; }
    const bool& getActive() const { return active_; }
    bool& getActive() { return active_; }
    void setActive(const bool& v) { active_ = v; }

protected:
    std::string id_; // идентификатор
    std::string email_; // email
    std::string passwordHash_; // хэш пароля
    std::string firstName_; // имя
    std::string lastName_; // фамилия
    Address address_; // адрес
    std::string phone_; // телефон
    long long createdAt_ = 0; // дата создания
    bool active_ = false; // аккаунт активен
};

} // namespace ecommerce

#endif // ECOMMERCE_USER_H
