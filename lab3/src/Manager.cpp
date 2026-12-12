#include "ecommerce/Manager.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Manager::assignTask(const std::string& userId, const std::string& task) {
    if (userId.empty() || task.empty()) throw UserNotFoundException("empty user or task"); tasksAssigned_++;
}

std::string Manager::reviewPerformance(const std::string& userId) const {
    if (userId.empty()) throw UserNotFoundException("empty user"); return "Performance[" + userId + "]: good";
}

void Manager::approveRefund(ReturnRequest* req) {
    if (req == nullptr) throw ECommerceException("null request"); req->approve(this);
}

std::string Manager::generateReport() const {
    return department_ + ": employees=" + std::to_string(employeesManaged_.size()) + "; tasks=" + std::to_string(tasksAssigned_);
}

} // namespace ecommerce
