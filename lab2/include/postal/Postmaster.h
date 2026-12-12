#ifndef POSTAL_POSTMASTER_H
#define POSTAL_POSTMASTER_H

#include <string>
#include <vector>

namespace postal {
    class Complaint;
    class Insurance;
    class InsuredMail;
    class MailItem;
    class PostOffice;
    class Postman;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс Postmaster (наследник Person)
class Postmaster : public Person {
public:
    Postmaster() = default;
    virtual ~Postmaster() = default;
    void authorizeInsured(InsuredMail* mail);
    void resolveComplaint(Complaint* c);
    long long approveCompensation(const Insurance& ins, long long amount);
    std::string reviewDailyReport() const;
    void assignPostman(MailItem* item, Postman* p);
    void closeOffice();
    const std::string& getEmployeeId() const { return employeeId_; }
    std::string& getEmployeeId() { return employeeId_; }
    void setEmployeeId(const std::string& v) { employeeId_ = v; }
    PostOffice* getManagedOffice() const { return managedOffice_; }
    void setManagedOffice(PostOffice* v) { managedOffice_ = v; }
    const int& getAuthorizationLevel() const { return authorizationLevel_; }
    int& getAuthorizationLevel() { return authorizationLevel_; }
    void setAuthorizationLevel(const int& v) { authorizationLevel_ = v; }
    const long long& getDecisions() const { return decisions_; }
    long long& getDecisions() { return decisions_; }
    void setDecisions(const long long& v) { decisions_ = v; }

protected:
    std::string employeeId_; // табельный номер
    PostOffice* managedOffice_ = nullptr; // отделение
    int authorizationLevel_ = 0; // уровень допуска (1-5)
    long long decisions_ = 0; // число решений
};

} // namespace postal

#endif // POSTAL_POSTMASTER_H
