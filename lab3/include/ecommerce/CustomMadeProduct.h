#ifndef ECOMMERCE_CUSTOMMADEPRODUCT_H
#define ECOMMERCE_CUSTOMMADEPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс CustomMadeProduct (наследник Product)
class CustomMadeProduct : public Product {
public:
    CustomMadeProduct() = default;
    virtual ~CustomMadeProduct() = default;
    Money calculateFinalPrice() override;
    long long collectDeposit();
    void startProduction();
    std::string describe() const override;
    bool validate() const override;
    const int& getProductionTimeDays() const { return productionTimeDays_; }
    int& getProductionTimeDays() { return productionTimeDays_; }
    void setProductionTimeDays(const int& v) { productionTimeDays_ = v; }
    const std::string& getCustomSpecs() const { return customSpecs_; }
    std::string& getCustomSpecs() { return customSpecs_; }
    void setCustomSpecs(const std::string& v) { customSpecs_ = v; }
    const bool& getDepositRequired() const { return depositRequired_; }
    bool& getDepositRequired() { return depositRequired_; }
    void setDepositRequired(const bool& v) { depositRequired_ = v; }
    const long long& getDepositAmountMinor() const { return depositAmountMinor_; }
    long long& getDepositAmountMinor() { return depositAmountMinor_; }
    void setDepositAmountMinor(const long long& v) { depositAmountMinor_ = v; }
    const bool& getProductionStarted() const { return productionStarted_; }
    bool& getProductionStarted() { return productionStarted_; }
    void setProductionStarted(const bool& v) { productionStarted_ = v; }

protected:
    int productionTimeDays_ = 0; // срок производства
    std::string customSpecs_; // спецификация заказа
    bool depositRequired_ = false; // нужен задаток
    long long depositAmountMinor_ = 0; // сумма задатка
    bool productionStarted_ = false; // производство начато
};

} // namespace ecommerce

#endif // ECOMMERCE_CUSTOMMADEPRODUCT_H
