#ifndef ECOMMERCE_REWARDPOINT_H
#define ECOMMERCE_REWARDPOINT_H

#include <ctime>
#include <string>


namespace ecommerce {

// Класс RewardPoint
class RewardPoint {
public:
    RewardPoint() = default;
    virtual ~RewardPoint() = default;
    bool isExpired() const;
    long long redeem();
    std::string describe() const;
    const long long& getAmount() const { return amount_; }
    long long& getAmount() { return amount_; }
    void setAmount(const long long& v) { amount_ = v; }
    const long long& getEarnedAt() const { return earnedAt_; }
    long long& getEarnedAt() { return earnedAt_; }
    void setEarnedAt(const long long& v) { earnedAt_ = v; }
    const long long& getExpiresAt() const { return expiresAt_; }
    long long& getExpiresAt() { return expiresAt_; }
    void setExpiresAt(const long long& v) { expiresAt_ = v; }
    const std::string& getSource() const { return source_; }
    std::string& getSource() { return source_; }
    void setSource(const std::string& v) { source_ = v; }
    const bool& getRedeemed() const { return redeemed_; }
    bool& getRedeemed() { return redeemed_; }
    void setRedeemed(const bool& v) { redeemed_ = v; }

protected:
    long long amount_ = 0; // количество баллов
    long long earnedAt_ = 0; // когда начислены
    long long expiresAt_ = 0; // когда сгорают
    std::string source_; // источник
    bool redeemed_ = false; // использованы
};

} // namespace ecommerce

#endif // ECOMMERCE_REWARDPOINT_H
