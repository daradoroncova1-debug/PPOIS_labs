#ifndef POSTAL_POSTMAN_H
#define POSTAL_POSTMAN_H

#include <string>
#include <vector>

namespace postal {
    class MailItem;
    class Mailbox;
    class PostOffice;
    class Route;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс Postman (наследник Person)
class Postman : public Person {
public:
    Postman() = default;
    virtual ~Postman() = default;
    bool deliver(MailItem* item);
    std::vector<MailItem*> collectFromMailbox(Mailbox& box);
    void markUndeliverable(MailItem* item, const std::string& reason);
    void returnToOffice();
    void loadBag(const std::vector<MailItem*>& items);
    void signOff();
    const std::string& getEmployeeId() const { return employeeId_; }
    std::string& getEmployeeId() { return employeeId_; }
    void setEmployeeId(const std::string& v) { employeeId_ = v; }
    PostOffice* getAssignedOffice() const { return assignedOffice_; }
    void setAssignedOffice(PostOffice* v) { assignedOffice_ = v; }
    Route* getDeliveryRoute() const { return deliveryRoute_; }
    void setDeliveryRoute(Route* v) { deliveryRoute_ = v; }
    const std::vector<MailItem*>& getDeliveryBag() const { return deliveryBag_; }
    std::vector<MailItem*>& getDeliveryBag() { return deliveryBag_; }
    void setDeliveryBag(const std::vector<MailItem*>& v) { deliveryBag_ = v; }
    const long long& getShiftStart() const { return shiftStart_; }
    long long& getShiftStart() { return shiftStart_; }
    void setShiftStart(const long long& v) { shiftStart_ = v; }

protected:
    std::string employeeId_; // табельный номер
    PostOffice* assignedOffice_ = nullptr; // отделение
    Route* deliveryRoute_ = nullptr; // маршрут
    std::vector<MailItem*> deliveryBag_; // сумка с почтой
    long long shiftStart_ = 0; // начало смены
};

} // namespace postal

#endif // POSTAL_POSTMAN_H
