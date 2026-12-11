#ifndef POSTAL_CUSTOMER_H
#define POSTAL_CUSTOMER_H

#include <ctime>
#include <string>

namespace postal {
    class Sender;
} // namespace postal

#include "postal/Address.h"

namespace postal {

// Класс Customer
class Customer {
public:
    Customer() = default;
    virtual ~Customer() = default;
    void registerCustomer();
    void updateProfile(Sender* s);
    long long earnPoints(long long amount);
    long long redeemPoints(long long qty);
    std::string describe() const;
    const std::string& getCustomerId() const { return customerId_; }
    std::string& getCustomerId() { return customerId_; }
    void setCustomerId(const std::string& v) { customerId_ = v; }
    const Address& getRegisteredAddress() const { return registeredAddress_; }
    Address& getRegisteredAddress() { return registeredAddress_; }
    void setRegisteredAddress(const Address& v) { registeredAddress_ = v; }
    Sender* getSenderProfile() const { return senderProfile_; }
    void setSenderProfile(Sender* v) { senderProfile_ = v; }
    const long long& getLoyaltyPoints() const { return loyaltyPoints_; }
    long long& getLoyaltyPoints() { return loyaltyPoints_; }
    void setLoyaltyPoints(const long long& v) { loyaltyPoints_ = v; }

protected:
    std::string customerId_; // ид клиента
    Address registeredAddress_; // адрес
    Sender* senderProfile_ = nullptr; // профиль отправителя
    long long loyaltyPoints_ = 0; // бонусные баллы
};

} // namespace postal

#endif // POSTAL_CUSTOMER_H
