#ifndef POSTAL_CUSTOMSOFFICER_H
#define POSTAL_CUSTOMSOFFICER_H

#include <string>

namespace postal {
    class CustomsDeclaration;
    class InternationalMail;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс CustomsOfficer (наследник Person)
class CustomsOfficer : public Person {
public:
    CustomsOfficer() = default;
    virtual ~CustomsOfficer() = default;
    bool inspect(InternationalMail* mail);
    void clearCustoms(CustomsDeclaration* decl);
    void rejectItem(InternationalMail* mail, const std::string& reason);
    long long applyTariff(CustomsDeclaration* decl, double rate);
    std::string logInspection() const;
    const std::string& getEmployeeId() const { return employeeId_; }
    std::string& getEmployeeId() { return employeeId_; }
    void setEmployeeId(const std::string& v) { employeeId_ = v; }
    const std::string& getCountry() const { return country_; }
    std::string& getCountry() { return country_; }
    void setCountry(const std::string& v) { country_ = v; }
    const long long& getClearanceCount() const { return clearanceCount_; }
    long long& getClearanceCount() { return clearanceCount_; }
    void setClearanceCount(const long long& v) { clearanceCount_ = v; }
    const long long& getRejectedCount() const { return rejectedCount_; }
    long long& getRejectedCount() { return rejectedCount_; }
    void setRejectedCount(const long long& v) { rejectedCount_ = v; }

protected:
    std::string employeeId_; // табельный номер
    std::string country_; // страна
    long long clearanceCount_ = 0; // пропущено
    long long rejectedCount_ = 0; // отклонено
};

} // namespace postal

#endif // POSTAL_CUSTOMSOFFICER_H
