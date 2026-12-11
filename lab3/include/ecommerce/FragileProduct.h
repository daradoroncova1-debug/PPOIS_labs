#ifndef ECOMMERCE_FRAGILEPRODUCT_H
#define ECOMMERCE_FRAGILEPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс FragileProduct (наследник Product)
class FragileProduct : public Product {
public:
    FragileProduct() = default;
    virtual ~FragileProduct() = default;
    Money calculateFinalPrice() override;
    long long calculateInsurance() const;
    bool validatePackaging() const;
    std::string describe() const override;
    const std::string& getHandlingInstructions() const { return handlingInstructions_; }
    std::string& getHandlingInstructions() { return handlingInstructions_; }
    void setHandlingInstructions(const std::string& v) { handlingInstructions_ = v; }
    const int& getPackagingLevel() const { return packagingLevel_; }
    int& getPackagingLevel() { return packagingLevel_; }
    void setPackagingLevel(const int& v) { packagingLevel_ = v; }
    const bool& getInsuranceRequired() const { return insuranceRequired_; }
    bool& getInsuranceRequired() { return insuranceRequired_; }
    void setInsuranceRequired(const bool& v) { insuranceRequired_ = v; }
    const long long& getInsuranceAmountMinor() const { return insuranceAmountMinor_; }
    long long& getInsuranceAmountMinor() { return insuranceAmountMinor_; }
    void setInsuranceAmountMinor(const long long& v) { insuranceAmountMinor_ = v; }

protected:
    std::string handlingInstructions_; // инструкции обращения
    int packagingLevel_ = 0; // уровень упаковки 1..5
    bool insuranceRequired_ = false; // требуется страховка
    long long insuranceAmountMinor_ = 0; // сумма страховки
};

} // namespace ecommerce

#endif // ECOMMERCE_FRAGILEPRODUCT_H
