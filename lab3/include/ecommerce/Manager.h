#ifndef ECOMMERCE_MANAGER_H
#define ECOMMERCE_MANAGER_H

#include <string>
#include <vector>

namespace ecommerce {
    class ReturnRequest;
} // namespace ecommerce

#include "ecommerce/User.h"

namespace ecommerce {

// Класс Manager (наследник User)
class Manager : public User {
public:
    Manager() = default;
    virtual ~Manager() = default;
    void assignTask(const std::string& userId, const std::string& task);
    std::string reviewPerformance(const std::string& userId) const;
    void approveRefund(ReturnRequest* req);
    std::string generateReport() const;
    const std::string& getDepartment() const { return department_; }
    std::string& getDepartment() { return department_; }
    void setDepartment(const std::string& v) { department_ = v; }
    const std::vector<User*>& getEmployeesManaged() const { return employeesManaged_; }
    std::vector<User*>& getEmployeesManaged() { return employeesManaged_; }
    void setEmployeesManaged(const std::vector<User*>& v) { employeesManaged_ = v; }
    const long long& getTasksAssigned() const { return tasksAssigned_; }
    long long& getTasksAssigned() { return tasksAssigned_; }
    void setTasksAssigned(const long long& v) { tasksAssigned_ = v; }

protected:
    std::string department_; // отдел
    std::vector<User*> employeesManaged_; // подчинённые
    long long tasksAssigned_ = 0; // задач назначено
};

} // namespace ecommerce

#endif // ECOMMERCE_MANAGER_H
