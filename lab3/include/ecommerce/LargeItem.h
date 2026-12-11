#ifndef ECOMMERCE_LARGEITEM_H
#define ECOMMERCE_LARGEITEM_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс LargeItem (наследник Product)
class LargeItem : public Product {
public:
    LargeItem() = default;
    virtual ~LargeItem() = default;
    Money calculateFinalPrice() override;
    bool scheduleDelivery(long long slot);
    long long calculateInstallationFee() const;
    std::string describe() const override;
    const bool& getDeliveryRequiresTeam() const { return deliveryRequiresTeam_; }
    bool& getDeliveryRequiresTeam() { return deliveryRequiresTeam_; }
    void setDeliveryRequiresTeam(const bool& v) { deliveryRequiresTeam_ = v; }
    const bool& getInstallationIncluded() const { return installationIncluded_; }
    bool& getInstallationIncluded() { return installationIncluded_; }
    void setInstallationIncluded(const bool& v) { installationIncluded_ = v; }
    const std::string& getWeightClass() const { return weightClass_; }
    std::string& getWeightClass() { return weightClass_; }
    void setWeightClass(const std::string& v) { weightClass_ = v; }
    const long long& getDeliveryFee() const { return deliveryFee_; }
    long long& getDeliveryFee() { return deliveryFee_; }
    void setDeliveryFee(const long long& v) { deliveryFee_ = v; }

protected:
    bool deliveryRequiresTeam_ = false; // нужна бригада доставки
    bool installationIncluded_ = false; // включена установка
    std::string weightClass_; // класс веса
    long long deliveryFee_ = 0; // плата за доставку
};

} // namespace ecommerce

#endif // ECOMMERCE_LARGEITEM_H
