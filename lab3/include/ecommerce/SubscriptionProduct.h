#ifndef ECOMMERCE_SUBSCRIPTIONPRODUCT_H
#define ECOMMERCE_SUBSCRIPTIONPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс SubscriptionProduct (наследник Product)
class SubscriptionProduct : public Product {
public:
    SubscriptionProduct() = default;
    virtual ~SubscriptionProduct() = default;
    Money calculateFinalPrice() override;
    bool startTrial(const std::string& customerId);
    void cancel(const std::string& customerId);
    bool renew(const std::string& customerId);
    std::string describe() const override;
    const int& getBillingCycleDays() const { return billingCycleDays_; }
    int& getBillingCycleDays() { return billingCycleDays_; }
    void setBillingCycleDays(const int& v) { billingCycleDays_ = v; }
    const int& getTrialPeriodDays() const { return trialPeriodDays_; }
    int& getTrialPeriodDays() { return trialPeriodDays_; }
    void setTrialPeriodDays(const int& v) { trialPeriodDays_ = v; }
    const bool& getAutoRenew() const { return autoRenew_; }
    bool& getAutoRenew() { return autoRenew_; }
    void setAutoRenew(const bool& v) { autoRenew_ = v; }
    const long long& getActiveSubscribers() const { return activeSubscribers_; }
    long long& getActiveSubscribers() { return activeSubscribers_; }
    void setActiveSubscribers(const long long& v) { activeSubscribers_ = v; }

protected:
    int billingCycleDays_ = 0; // период списания (дни)
    int trialPeriodDays_ = 0; // пробный период (дни)
    bool autoRenew_ = false; // автопродление
    long long activeSubscribers_ = 0; // активных подписчиков
};

} // namespace ecommerce

#endif // ECOMMERCE_SUBSCRIPTIONPRODUCT_H
