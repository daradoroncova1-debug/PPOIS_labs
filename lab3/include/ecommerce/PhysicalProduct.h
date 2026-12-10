#ifndef ECOMMERCE_PHYSICALPRODUCT_H
#define ECOMMERCE_PHYSICALPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс PhysicalProduct (наследник Product)
class PhysicalProduct : public Product {
public:
    PhysicalProduct() = default;
    virtual ~PhysicalProduct() = default;
    Money calculateFinalPrice() override;
    long long calculateShipping(const std::string& zone) const;
    bool requiresSpecialHandling() const;
    std::string describe() const override;
    bool validate() const override;
    const long long& getWeightGrams() const { return weightGrams_; }
    long long& getWeightGrams() { return weightGrams_; }
    void setWeightGrams(const long long& v) { weightGrams_ = v; }
    const std::string& getDimensions() const { return dimensions_; }
    std::string& getDimensions() { return dimensions_; }
    void setDimensions(const std::string& v) { dimensions_ = v; }
    const std::string& getShippingClass() const { return shippingClass_; }
    std::string& getShippingClass() { return shippingClass_; }
    void setShippingClass(const std::string& v) { shippingClass_ = v; }
    const bool& getRequiresAssembly() const { return requiresAssembly_; }
    bool& getRequiresAssembly() { return requiresAssembly_; }
    void setRequiresAssembly(const bool& v) { requiresAssembly_ = v; }
    const std::string& getCountryOfOrigin() const { return countryOfOrigin_; }
    std::string& getCountryOfOrigin() { return countryOfOrigin_; }
    void setCountryOfOrigin(const std::string& v) { countryOfOrigin_ = v; }

protected:
    long long weightGrams_ = 0; // масса в граммах
    std::string dimensions_; // габариты ДхШхВ
    std::string shippingClass_; // класс доставки
    bool requiresAssembly_ = false; // требуется сборка
    std::string countryOfOrigin_; // страна происхождения
};

} // namespace ecommerce

#endif // ECOMMERCE_PHYSICALPRODUCT_H
