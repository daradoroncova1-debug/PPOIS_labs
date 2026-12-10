#include "ecommerce/NotificationService.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void NotificationService::notify(const std::string& userId, const std::string& message) {
    if (userId.empty()) throw ECommerceException("empty user"); if (message.empty()) throw ECommerceException("empty message"); sentCount_++;
}

void NotificationService::subscribe(const std::string& channel) {
    if (channel.empty()) throw ECommerceException("empty channel"); subscribers_.push_back(channel);
}

void NotificationService::unsubscribe(const std::string& channel) {
    auto it = std::find(subscribers_.begin(), subscribers_.end(), channel); if (it == subscribers_.end()) throw ECommerceException("not subscribed"); subscribers_.erase(it);
}

std::string NotificationService::logActivity() const {
    return "sent=" + std::to_string(sentCount_) + "; failed=" + std::to_string(failedCount_) + "; subs=" + std::to_string(subscribers_.size());
}

} // namespace ecommerce
