#include "ecommerce/Admin.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void Admin::banUser(const std::string& userId) {
    if (userId.empty()) throw UserNotFoundException("empty user id"); bannedUsersCount_++;
}

void Admin::approveProduct(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); if (!p->validate()) throw ECommerceException("product invalid");
}

void Admin::resolveTicket(Ticket* t) {
    if (t == nullptr) throw ECommerceException("null ticket"); t->close();
}

std::string Admin::viewReports() const {
    return "banned=" + std::to_string(bannedUsersCount_) + "; perms=" + std::to_string(permissions_.size());
}

void Admin::manageRoles(const std::string& userId, const std::string& role) {
    if (userId.empty() || role.empty()) throw UserNotFoundException("empty user or role"); permissions_.push_back(role);
}

} // namespace ecommerce
