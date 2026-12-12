#ifndef POSTAL_STORAGEUNIT_H
#define POSTAL_STORAGEUNIT_H

#include <string>

#include "postal/MailItem.h"

namespace postal {

// Класс StorageUnit
class StorageUnit {
public:
    StorageUnit() = default;
    virtual ~StorageUnit() = default;
    void store(MailItem* item);
    MailItem* retrieve();
    bool isAvailable() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::string& getDimensions() const { return dimensions_; }
    std::string& getDimensions() { return dimensions_; }
    void setDimensions(const std::string& v) { dimensions_ = v; }
    const bool& getOccupied() const { return occupied_; }
    bool& getOccupied() { return occupied_; }
    void setOccupied(const bool& v) { occupied_ = v; }
    MailItem* getAssignedItem() const { return assignedItem_; }
    void setAssignedItem(MailItem* v) { assignedItem_ = v; }

protected:
    std::string code_; // код
    std::string dimensions_; // габариты
    bool occupied_ = false; // занят
    MailItem* assignedItem_ = nullptr; // присвоенное отправление
};

} // namespace postal

#endif // POSTAL_STORAGEUNIT_H
