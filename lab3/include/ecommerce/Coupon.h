#ifndef ECOMMERCE_COUPON_H
#define ECOMMERCE_COUPON_H

#include <ctime>
#include <string>

namespace ecommerce {
    class Discount;
} // namespace ecommerce


namespace ecommerce {

// Класс Coupon
class Coupon {
public:
    Coupon() = default;
    virtual ~Coupon() = default;
    void redeem();
    bool isValid() const;
    std::string describe() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    Discount* getDiscount() const { return discount_; }
    void setDiscount(Discount* v) { discount_ = v; }
    const int& getUsageLimit() const { return usageLimit_; }
    int& getUsageLimit() { return usageLimit_; }
    void setUsageLimit(const int& v) { usageLimit_ = v; }
    const int& getUsedCount() const { return usedCount_; }
    int& getUsedCount() { return usedCount_; }
    void setUsedCount(const int& v) { usedCount_ = v; }
    const long long& getExpiresAt() const { return expiresAt_; }
    long long& getExpiresAt() { return expiresAt_; }
    void setExpiresAt(const long long& v) { expiresAt_ = v; }
    const bool& getActive() const { return active_; }
    bool& getActive() { return active_; }
    void setActive(const bool& v) { active_ = v; }

protected:
    std::string code_; // код купона
    Discount* discount_ = nullptr; // скидка
    int usageLimit_ = 0; // лимит использований
    int usedCount_ = 0; // использовано
    long long expiresAt_ = 0; // срок действия
    bool active_ = false; // активен
};

} // namespace ecommerce

#endif // ECOMMERCE_COUPON_H
