#ifndef POSTAL_REGISTEREDMAIL_H
#define POSTAL_REGISTEREDMAIL_H

#include <string>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс RegisteredMail (наследник MailItem)
class RegisteredMail : public MailItem {
public:
    RegisteredMail() = default;
    virtual ~RegisteredMail() = default;
    Money calculatePostage() override;
    void requireSignature();
    bool verifyRegistration() const;
    std::string describe() const;
    const std::string& getRegistrationNumber() const { return registrationNumber_; }
    std::string& getRegistrationNumber() { return registrationNumber_; }
    void setRegistrationNumber(const std::string& v) { registrationNumber_ = v; }
    const bool& getSignatureRequired() const { return signatureRequired_; }
    bool& getSignatureRequired() { return signatureRequired_; }
    void setSignatureRequired(const bool& v) { signatureRequired_ = v; }
    const long long& getRegisteredAt() const { return registeredAt_; }
    long long& getRegisteredAt() { return registeredAt_; }
    void setRegisteredAt(const long long& v) { registeredAt_ = v; }

protected:
    std::string registrationNumber_; // регистрационный номер
    bool signatureRequired_ = false; // нужна подпись
    long long registeredAt_ = 0; // когда зарегистрировано
};

} // namespace postal

#endif // POSTAL_REGISTEREDMAIL_H
