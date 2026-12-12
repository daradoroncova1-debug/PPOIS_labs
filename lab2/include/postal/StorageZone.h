#ifndef POSTAL_STORAGEZONE_H
#define POSTAL_STORAGEZONE_H

#include <algorithm>
#include <string>
#include <vector>

namespace postal {
    class MailItem;
} // namespace postal

#include "postal/StorageUnit.h"

namespace postal {

// Класс StorageZone
class StorageZone {
public:
    StorageZone() = default;
    virtual ~StorageZone() = default;
    void addItem(MailItem* item);
    void removeItem(MailItem* item);
    bool checkCapacity() const;
    void assignUnit(MailItem* item);
    const std::string& getZoneId() const { return zoneId_; }
    std::string& getZoneId() { return zoneId_; }
    void setZoneId(const std::string& v) { zoneId_ = v; }
    const std::string& getType() const { return type_; }
    std::string& getType() { return type_; }
    void setType(const std::string& v) { type_ = v; }
    const long long& getCapacity() const { return capacity_; }
    long long& getCapacity() { return capacity_; }
    void setCapacity(const long long& v) { capacity_ = v; }
    const std::vector<StorageUnit>& getUnits() const { return units_; }
    std::vector<StorageUnit>& getUnits() { return units_; }
    void setUnits(const std::vector<StorageUnit>& v) { units_ = v; }
    const std::vector<MailItem*>& getItems() const { return items_; }
    std::vector<MailItem*>& getItems() { return items_; }
    void setItems(const std::vector<MailItem*>& v) { items_ = v; }

protected:
    std::string zoneId_; // ид зоны
    std::string type_; // тип (sorted/perishable/fragile)
    long long capacity_ = 0; // вместимость
    std::vector<StorageUnit> units_; // ячейки
    std::vector<MailItem*> items_; // отправления
};

} // namespace postal

#endif // POSTAL_STORAGEZONE_H
