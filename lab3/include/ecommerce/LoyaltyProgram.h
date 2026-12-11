#ifndef ECOMMERCE_LOYALTYPROGRAM_H
#define ECOMMERCE_LOYALTYPROGRAM_H

#include <string>

namespace ecommerce {
    class Customer;
} // namespace ecommerce


namespace ecommerce {

// Класс LoyaltyProgram
class LoyaltyProgram {
public:
    LoyaltyProgram() = default;
    virtual ~LoyaltyProgram() = default;
    void earnPoints(long long amount);
    long long redeemPoints(long long qty);
    std::string checkTierUpgrade();
    std::string describe() const;
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const long long& getPoints() const { return points_; }
    long long& getPoints() { return points_; }
    void setPoints(const long long& v) { points_ = v; }
    const std::string& getTier() const { return tier_; }
    std::string& getTier() { return tier_; }
    void setTier(const std::string& v) { tier_ = v; }
    const long long& getExpiresAt() const { return expiresAt_; }
    long long& getExpiresAt() { return expiresAt_; }
    void setExpiresAt(const long long& v) { expiresAt_ = v; }
    const long long& getTotalSpentMinor() const { return totalSpentMinor_; }
    long long& getTotalSpentMinor() { return totalSpentMinor_; }
    void setTotalSpentMinor(const long long& v) { totalSpentMinor_ = v; }

protected:
    Customer* customer_ = nullptr; // участник
    long long points_ = 0; // баллы
    std::string tier_; // уровень
    long long expiresAt_ = 0; // срок действия
    long long totalSpentMinor_ = 0; // всего потрачено
};

} // namespace ecommerce

#endif // ECOMMERCE_LOYALTYPROGRAM_H
