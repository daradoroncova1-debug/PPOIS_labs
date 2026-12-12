#ifndef POSTAL_INSUREDMAIL_H
#define POSTAL_INSUREDMAIL_H

#include <string>

#include "postal/Insurance.h"
#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс InsuredMail (наследник MailItem)
class InsuredMail : public MailItem {
public:
    InsuredMail() = default;
    virtual ~InsuredMail() = default;
    Money calculatePostage() override;
    long long calculatePremium();
    long long fileClaim(const std::string& reason);
    long long compensateIfLost();
    std::string describe() const;
    const Insurance& getInsurance() const { return insurance_; }
    Insurance& getInsurance() { return insurance_; }
    void setInsurance(const Insurance& v) { insurance_ = v; }
    const long long& getDeclaredValueMinor() const { return declaredValueMinor_; }
    long long& getDeclaredValueMinor() { return declaredValueMinor_; }
    void setDeclaredValueMinor(const long long& v) { declaredValueMinor_ = v; }
    const std::string& getPolicyNumber() const { return policyNumber_; }
    std::string& getPolicyNumber() { return policyNumber_; }
    void setPolicyNumber(const std::string& v) { policyNumber_ = v; }
    const bool& getClaimEligible() const { return claimEligible_; }
    bool& getClaimEligible() { return claimEligible_; }
    void setClaimEligible(const bool& v) { claimEligible_ = v; }

protected:
    Insurance insurance_; // страховка
    long long declaredValueMinor_ = 0; // объявленная ценность
    std::string policyNumber_; // номер полиса
    bool claimEligible_ = false; // можно заявить о страховом случае
};

} // namespace postal

#endif // POSTAL_INSUREDMAIL_H
