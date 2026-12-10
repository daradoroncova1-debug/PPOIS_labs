#ifndef ECOMMERCE_ADMIN_H
#define ECOMMERCE_ADMIN_H

#include <string>
#include <vector>

namespace ecommerce {
    class Product;
    class Ticket;
} // namespace ecommerce

#include "ecommerce/User.h"

namespace ecommerce {

// Класс Admin (наследник User)
class Admin : public User {
public:
    Admin() = default;
    virtual ~Admin() = default;
    void banUser(const std::string& userId);
    void approveProduct(Product* p);
    void resolveTicket(Ticket* t);
    std::string viewReports() const;
    void manageRoles(const std::string& userId, const std::string& role);
    const std::vector<std::string>& getPermissions() const { return permissions_; }
    std::vector<std::string>& getPermissions() { return permissions_; }
    void setPermissions(const std::vector<std::string>& v) { permissions_ = v; }
    const long long& getLastLoginAt() const { return lastLoginAt_; }
    long long& getLastLoginAt() { return lastLoginAt_; }
    void setLastLoginAt(const long long& v) { lastLoginAt_ = v; }
    const long long& getBannedUsersCount() const { return bannedUsersCount_; }
    long long& getBannedUsersCount() { return bannedUsersCount_; }
    void setBannedUsersCount(const long long& v) { bannedUsersCount_ = v; }

protected:
    std::vector<std::string> permissions_; // права доступа
    long long lastLoginAt_ = 0; // последний вход
    long long bannedUsersCount_ = 0; // заблокировано пользователей
};

} // namespace ecommerce

#endif // ECOMMERCE_ADMIN_H
