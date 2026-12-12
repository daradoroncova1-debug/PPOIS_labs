#ifndef POSTAL_POSTAGE_H
#define POSTAL_POSTAGE_H

#include <string>

#include "postal/DeliveryZone.h"
#include "postal/MailCategory.h"
#include "postal/Money.h"
#include "postal/Weight.h"

namespace postal {

// Класс Postage
class Postage {
public:
    Postage() = default;
    explicit Postage(const Money& amount, const Weight& weight, const MailCategory& category, const DeliveryZone& zone, bool paid) : amount_(amount), weight_(weight), category_(category), zone_(zone), paid_(paid) {}
    virtual ~Postage() = default;
    Money calculate();
    Money applyDiscount(int percent);
    std::string format() const;
    std::string breakdown() const;
    bool isPaid() const;
    const Money& getAmount() const { return amount_; }
    Money& getAmount() { return amount_; }
    void setAmount(const Money& v) { amount_ = v; }
    const Weight& getWeight() const { return weight_; }
    Weight& getWeight() { return weight_; }
    void setWeight(const Weight& v) { weight_ = v; }
    const MailCategory& getCategory() const { return category_; }
    MailCategory& getCategory() { return category_; }
    void setCategory(const MailCategory& v) { category_ = v; }
    const DeliveryZone& getZone() const { return zone_; }
    DeliveryZone& getZone() { return zone_; }
    void setZone(const DeliveryZone& v) { zone_ = v; }
    const bool& getPaid() const { return paid_; }
    bool& getPaid() { return paid_; }
    void setPaid(const bool& v) { paid_ = v; }

protected:
    Money amount_; // сумма
    Weight weight_; // вес
    MailCategory category_; // категория
    DeliveryZone zone_; // зона
    bool paid_ = false; // оплачено ли
};

} // namespace postal

#endif // POSTAL_POSTAGE_H
