#ifndef ECOMMERCE_REFURBISHEDPRODUCT_H
#define ECOMMERCE_REFURBISHEDPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс RefurbishedProduct (наследник Product)
class RefurbishedProduct : public Product {
public:
    RefurbishedProduct() = default;
    virtual ~RefurbishedProduct() = default;
    Money calculateFinalPrice() override;
    bool validateCertification() const;
    std::string describe() const override;
    const std::string& getOriginalDefect() const { return originalDefect_; }
    std::string& getOriginalDefect() { return originalDefect_; }
    void setOriginalDefect(const std::string& v) { originalDefect_ = v; }
    const long long& getRefurbishmentDate() const { return refurbishmentDate_; }
    long long& getRefurbishmentDate() { return refurbishmentDate_; }
    void setRefurbishmentDate(const long long& v) { refurbishmentDate_ = v; }
    const int& getWarrantyMonths() const { return warrantyMonths_; }
    int& getWarrantyMonths() { return warrantyMonths_; }
    void setWarrantyMonths(const int& v) { warrantyMonths_ = v; }
    const bool& getCertified() const { return certified_; }
    bool& getCertified() { return certified_; }
    void setCertified(const bool& v) { certified_ = v; }

protected:
    std::string originalDefect_; // исходный дефект
    long long refurbishmentDate_ = 0; // дата восстановления
    int warrantyMonths_ = 0; // гарантия месяцы
    bool certified_ = false; // сертифицирован
};

} // namespace ecommerce

#endif // ECOMMERCE_REFURBISHEDPRODUCT_H
