#include "ecommerce/User.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

bool User::authenticate(const std::string& password) const {
    if (password.empty()) throw InvalidCredentialsException("empty password"); return active_ && passwordHash_ == "hash:" + password;
}

void User::changePassword(const std::string& oldPwd, const std::string& newPwd) {
    if (!authenticate(oldPwd)) throw InvalidCredentialsException("bad old password"); if (newPwd.size() < 6) throw InvalidCredentialsException("password too short"); passwordHash_ = "hash:" + newPwd;
}

void User::updateProfile(const Address& a) {
    if (!a.validate()) throw InvalidAddressException("bad address"); address_ = a;
}

void User::deactivate() {
    active_ = false;
}

std::string User::getFullName() const {
    return firstName_ + " " + lastName_;
}

} // namespace ecommerce
