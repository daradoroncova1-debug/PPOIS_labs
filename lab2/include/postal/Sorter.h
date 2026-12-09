#ifndef POSTAL_SORTER_H
#define POSTAL_SORTER_H

#include <string>

namespace postal {
    class MailItem;
    class SortingCenter;
} // namespace postal

#include "postal/Person.h"

namespace postal {

// Класс Sorter (наследник Person)
class Sorter : public Person {
public:
    Sorter() = default;
    virtual ~Sorter() = default;
    void sortMail(MailItem* item);
    void scanItem(MailItem* item);
    void assignBin(MailItem* item);
    long long reportDailyCount() const;
    void startShift();
    const std::string& getEmployeeId() const { return employeeId_; }
    std::string& getEmployeeId() { return employeeId_; }
    void setEmployeeId(const std::string& v) { employeeId_ = v; }
    SortingCenter* getAssignedCenter() const { return assignedCenter_; }
    void setAssignedCenter(SortingCenter* v) { assignedCenter_ = v; }
    const long long& getProcessedCount() const { return processedCount_; }
    long long& getProcessedCount() { return processedCount_; }
    void setProcessedCount(const long long& v) { processedCount_ = v; }

protected:
    std::string employeeId_; // табельный номер
    SortingCenter* assignedCenter_ = nullptr; // сорт. центр
    long long processedCount_ = 0; // обработано сегодня
};

} // namespace postal

#endif // POSTAL_SORTER_H
