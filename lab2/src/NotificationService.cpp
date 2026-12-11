#include "postal/NotificationService.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void NotificationService::notifySender(Sender* s, const std::string& event) {
    if (s == nullptr) throw PostalException("null sender"); (void)event; sentCount_++;
}

void NotificationService::notifyRecipient(Recipient* r, const std::string& event) {
    if (r == nullptr) throw PostalException("null recipient"); (void)event; sentCount_++;
}

bool NotificationService::sendSMS(const std::string& phone, const std::string& message) {
    if (phone.empty()) { failedCount_++; return false; } (void)message; sentCount_++; return true;
}

bool NotificationService::sendLetter(const Address& addr, const std::string& message) {
    if (!addr.validate()) { failedCount_++; return false; } (void)message; sentCount_++; return true;
}

std::string NotificationService::logActivity() const {
    return "sent=" + std::to_string(sentCount_) + "; failed=" + std::to_string(failedCount_);
}

} // namespace postal
