#ifndef POSTAL_INSURANCE_H
#define POSTAL_INSURANCE_H

#include <string>


namespace postal {

// Класс Insurance
class Insurance {
public:
    Insurance() = default;
    explicit Insurance(const std::string& policy, long long coverage, long long premium, long long issuedAt, bool valid) : policyNumber_(policy), coverageAmountMinor_(coverage), premiumMinor_(premium), issuedAt_(issuedAt), valid_(valid) {}
    virtual ~Insurance() = default;
    long long calculatePremium(int coveragePercent);
    long long fileClaim(const std::string& reason, long long amount);
    long long payOut(long long amount);
    bool validate();
    std::string describe() const;
    const std::string& getPolicyNumber() const { return policyNumber_; }
    std::string& getPolicyNumber() { return policyNumber_; }
    void setPolicyNumber(const std::string& v) { policyNumber_ = v; }
    const long long& getCoverageAmountMinor() const { return coverageAmountMinor_; }
    long long& getCoverageAmountMinor() { return coverageAmountMinor_; }
    void setCoverageAmountMinor(const long long& v) { coverageAmountMinor_ = v; }
    const long long& getPremiumMinor() const { return premiumMinor_; }
    long long& getPremiumMinor() { return premiumMinor_; }
    void setPremiumMinor(const long long& v) { premiumMinor_ = v; }
    const long long& getIssuedAt() const { return issuedAt_; }
    long long& getIssuedAt() { return issuedAt_; }
    void setIssuedAt(const long long& v) { issuedAt_ = v; }
    const bool& getValid() const { return valid_; }
    bool& getValid() { return valid_; }
    void setValid(const bool& v) { valid_ = v; }

protected:
    std::string policyNumber_; // номер полиса
    long long coverageAmountMinor_ = 0; // сумма покрытия
    long long premiumMinor_ = 0; // премия
    long long issuedAt_ = 0; // дата выдачи
    bool valid_ = false; // действителен
};

} // namespace postal

#endif // POSTAL_INSURANCE_H
