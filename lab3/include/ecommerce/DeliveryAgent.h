#ifndef ECOMMERCE_DELIVERYAGENT_H
#define ECOMMERCE_DELIVERYAGENT_H

#include <string>
#include <vector>

namespace ecommerce {
    class Shipment;
} // namespace ecommerce

#include "ecommerce/GPSPosition.h"
#include "ecommerce/User.h"

namespace ecommerce {

// Класс DeliveryAgent (наследник User)
class DeliveryAgent : public User {
public:
    DeliveryAgent() = default;
    virtual ~DeliveryAgent() = default;
    void pickupShipment(Shipment* s);
    void deliver(Shipment* s);
    void markFailed(Shipment* s, const std::string& reason);
    void updateLocation(const GPSPosition& loc);
    const std::string& getVehicleId() const { return vehicleId_; }
    std::string& getVehicleId() { return vehicleId_; }
    void setVehicleId(const std::string& v) { vehicleId_ = v; }
    const GPSPosition& getCurrentLocation() const { return currentLocation_; }
    GPSPosition& getCurrentLocation() { return currentLocation_; }
    void setCurrentLocation(const GPSPosition& v) { currentLocation_ = v; }
    const std::vector<Shipment*>& getAssignedShipments() const { return assignedShipments_; }
    std::vector<Shipment*>& getAssignedShipments() { return assignedShipments_; }
    void setAssignedShipments(const std::vector<Shipment*>& v) { assignedShipments_ = v; }
    const long long& getHoursWorked() const { return hoursWorked_; }
    long long& getHoursWorked() { return hoursWorked_; }
    void setHoursWorked(const long long& v) { hoursWorked_ = v; }

protected:
    std::string vehicleId_; // ид транспорта
    GPSPosition currentLocation_; // текущая позиция
    std::vector<Shipment*> assignedShipments_; // назначенные отправления
    long long hoursWorked_ = 0; // отработано часов
};

} // namespace ecommerce

#endif // ECOMMERCE_DELIVERYAGENT_H
