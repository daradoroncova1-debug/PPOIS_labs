#ifndef POSTAL_MAILCARRIER_H
#define POSTAL_MAILCARRIER_H

#include <string>
#include <vector>

namespace postal {
    class DeliveryVehicle;
    class MailItem;
    class Route;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс MailCarrier (наследник Person)
class MailCarrier : public Person {
public:
    MailCarrier() = default;
    virtual ~MailCarrier() = default;
    void load(const std::vector<MailItem*>& items);
    void driveRoute(Route* route);
    void unload();
    void reportDelay(const std::string& reason);
    void rest();
    const std::string& getEmployeeId() const { return employeeId_; }
    std::string& getEmployeeId() { return employeeId_; }
    void setEmployeeId(const std::string& v) { employeeId_ = v; }
    const std::string& getLicenseNumber() const { return licenseNumber_; }
    std::string& getLicenseNumber() { return licenseNumber_; }
    void setLicenseNumber(const std::string& v) { licenseNumber_ = v; }
    DeliveryVehicle* getAssignedVehicle() const { return assignedVehicle_; }
    void setAssignedVehicle(DeliveryVehicle* v) { assignedVehicle_ = v; }
    Route* getCurrentRoute() const { return currentRoute_; }
    void setCurrentRoute(Route* v) { currentRoute_ = v; }
    const long long& getHoursWorked() const { return hoursWorked_; }
    long long& getHoursWorked() { return hoursWorked_; }
    void setHoursWorked(const long long& v) { hoursWorked_ = v; }

protected:
    std::string employeeId_; // табельный номер
    std::string licenseNumber_; // номер водительских прав
    DeliveryVehicle* assignedVehicle_ = nullptr; // транспорт
    Route* currentRoute_ = nullptr; // текущий маршрут
    long long hoursWorked_ = 0; // часов отработано
};

} // namespace postal

#endif // POSTAL_MAILCARRIER_H
