#ifndef ECOMMERCE_GIFTCARD_H
#define ECOMMERCE_GIFTCARD_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс GiftCard (наследник Product)
class GiftCard : public Product {
public:
    GiftCard() = default;
    virtual ~GiftCard() = default;
    Money calculateFinalPrice() override;
    bool redeem(const std::string& code);
    long long checkBalance() const;
    std::string describe() const override;
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const std::string& getRecipientEmail() const { return recipientEmail_; }
    std::string& getRecipientEmail() { return recipientEmail_; }
    void setRecipientEmail(const std::string& v) { recipientEmail_ = v; }
    const std::string& getRedemptionCode() const { return redemptionCode_; }
    std::string& getRedemptionCode() { return redemptionCode_; }
    void setRedemptionCode(const std::string& v) { redemptionCode_ = v; }
    const long long& getExpiresAt() const { return expiresAt_; }
    long long& getExpiresAt() { return expiresAt_; }
    void setExpiresAt(const long long& v) { expiresAt_ = v; }
    const bool& getRedeemed() const { return redeemed_; }
    bool& getRedeemed() { return redeemed_; }
    void setRedeemed(const bool& v) { redeemed_ = v; }

protected:
    long long amountMinor_ = 0; // номинал карты
    std::string recipientEmail_; // email получателя
    std::string redemptionCode_; // код активации
    long long expiresAt_ = 0; // срок действия
    bool redeemed_ = false; // активирована
};

} // namespace ecommerce

#endif // ECOMMERCE_GIFTCARD_H
