#include "ecommerce/EmailCampaign.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void EmailCampaign::send() {
    if (recipients_.empty()) throw ECommerceException("no recipients"); if (subject_.empty()) throw ECommerceException("empty subject"); sentAt_ = std::time(nullptr);
}

void EmailCampaign::schedule(long long timestamp) {
    if (timestamp <= 0) throw ECommerceException("bad timestamp"); sentAt_ = timestamp;
}

void EmailCampaign::trackOpen() {
    openRate_ = std::min(1.0, openRate_ + 0.01);
}

std::string EmailCampaign::describe() const {
    return campaignId_ + " [" + subject_ + ",rcpts=" + std::to_string(recipients_.size()) + "]";
}

} // namespace ecommerce
