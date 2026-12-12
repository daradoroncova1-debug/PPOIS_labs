#ifndef ECOMMERCE_PERISHABLEPRODUCT_H
#define ECOMMERCE_PERISHABLEPRODUCT_H

#include <ctime>
#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс PerishableProduct (наследник Product)
class PerishableProduct : public Product {
public:
    PerishableProduct() = default;
    virtual ~PerishableProduct() = default;
    Money calculateFinalPrice() override;
    bool checkFreshness() const;
    bool requiresColdChainTransport() const;
    std::string describe() const override;
    bool validate() const override;
    const long long& getExpiryTimestamp() const { return expiryTimestamp_; }
    long long& getExpiryTimestamp() { return expiryTimestamp_; }
    void setExpiryTimestamp(const long long& v) { expiryTimestamp_ = v; }
    const double& getStorageTemperature() const { return storageTemperature_; }
    double& getStorageTemperature() { return storageTemperature_; }
    void setStorageTemperature(const double& v) { storageTemperature_ = v; }
    const std::string& getBatchNumber() const { return batchNumber_; }
    std::string& getBatchNumber() { return batchNumber_; }
    void setBatchNumber(const std::string& v) { batchNumber_ = v; }
    const bool& getRequiresColdChain() const { return requiresColdChain_; }
    bool& getRequiresColdChain() { return requiresColdChain_; }
    void setRequiresColdChain(const bool& v) { requiresColdChain_ = v; }

protected:
    long long expiryTimestamp_ = 0; // срок годности
    double storageTemperature_ = 0.0; // температура хранения °C
    std::string batchNumber_; // номер партии
    bool requiresColdChain_ = false; // нужна холодовая цепь
};

} // namespace ecommerce

#endif // ECOMMERCE_PERISHABLEPRODUCT_H
