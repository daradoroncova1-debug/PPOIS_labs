#ifndef POSTAL_SORTINGCENTER_H
#define POSTAL_SORTINGCENTER_H

#include <string>
#include <vector>

namespace postal {
    class MailItem;
} // namespace postal

#include "postal/Address.h"
#include "postal/StorageZone.h"

namespace postal {

// Класс SortingCenter
class SortingCenter {
public:
    SortingCenter() = default;
    virtual ~SortingCenter() = default;
    void receiveBatch(const std::vector<MailItem*>& batch);
    void sortToDestinations();
    void dispatchToOffices();
    void registerZone(const StorageZone& z);
    std::string reportThroughput() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const Address& getLocation() const { return location_; }
    Address& getLocation() { return location_; }
    void setLocation(const Address& v) { location_ = v; }
    const long long& getCapacity() const { return capacity_; }
    long long& getCapacity() { return capacity_; }
    void setCapacity(const long long& v) { capacity_ = v; }
    const std::vector<StorageZone>& getZones() const { return zones_; }
    std::vector<StorageZone>& getZones() { return zones_; }
    void setZones(const std::vector<StorageZone>& v) { zones_ = v; }
    const long long& getIncomingCount() const { return incomingCount_; }
    long long& getIncomingCount() { return incomingCount_; }
    void setIncomingCount(const long long& v) { incomingCount_ = v; }

protected:
    std::string code_; // код
    Address location_; // адрес
    long long capacity_ = 0; // вместимость
    std::vector<StorageZone> zones_; // зоны хранения
    long long incomingCount_ = 0; // входящих сегодня
};

} // namespace postal

#endif // POSTAL_SORTINGCENTER_H
