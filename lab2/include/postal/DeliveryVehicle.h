#ifndef POSTAL_DELIVERYVEHICLE_H
#define POSTAL_DELIVERYVEHICLE_H

#include <algorithm>
#include <string>
#include <vector>

namespace postal {
    class MailCarrier;
    class MailItem;
    class Route;
} // namespace postal


namespace postal {

// Класс DeliveryVehicle
class DeliveryVehicle {
public:
    DeliveryVehicle() = default;
    virtual ~DeliveryVehicle() = default;
    void load(MailItem* item);
    void unload(MailItem* item);
    void startRoute();
    bool maintenanceCheck() const;
    std::string reportStatus() const;
    const std::string& getPlateNumber() const { return plateNumber_; }
    std::string& getPlateNumber() { return plateNumber_; }
    void setPlateNumber(const std::string& v) { plateNumber_ = v; }
    const std::string& getType() const { return type_; }
    std::string& getType() { return type_; }
    void setType(const std::string& v) { type_ = v; }
    const long long& getCapacityGrams() const { return capacityGrams_; }
    long long& getCapacityGrams() { return capacityGrams_; }
    void setCapacityGrams(const long long& v) { capacityGrams_ = v; }
    Route* getAssignedRoute() const { return assignedRoute_; }
    void setAssignedRoute(Route* v) { assignedRoute_ = v; }
    MailCarrier* getDriver() const { return driver_; }
    void setDriver(MailCarrier* v) { driver_ = v; }
    const std::vector<MailItem*>& getLoadedItems() const { return loadedItems_; }
    std::vector<MailItem*>& getLoadedItems() { return loadedItems_; }
    void setLoadedItems(const std::vector<MailItem*>& v) { loadedItems_ = v; }

protected:
    std::string plateNumber_; // номер
    std::string type_; // тип (van/truck)
    long long capacityGrams_ = 0; // вместимость
    Route* assignedRoute_ = nullptr; // маршрут
    MailCarrier* driver_ = nullptr; // водитель
    std::vector<MailItem*> loadedItems_; // загружено
};

} // namespace postal

#endif // POSTAL_DELIVERYVEHICLE_H
