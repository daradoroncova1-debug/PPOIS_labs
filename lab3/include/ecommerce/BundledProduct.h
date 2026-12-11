#ifndef ECOMMERCE_BUNDLEDPRODUCT_H
#define ECOMMERCE_BUNDLEDPRODUCT_H

#include <string>
#include <vector>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс BundledProduct (наследник Product)
class BundledProduct : public Product {
public:
    BundledProduct() = default;
    virtual ~BundledProduct() = default;
    Money calculateFinalPrice() override;
    long long calculateBundlePrice() const;
    void addItem(Product* p);
    std::string describe() const override;
    bool validate() const override;
    const std::vector<Product*>& getItems() const { return items_; }
    std::vector<Product*>& getItems() { return items_; }
    void setItems(const std::vector<Product*>& v) { items_ = v; }
    const int& getBundleDiscountPercent() const { return bundleDiscountPercent_; }
    int& getBundleDiscountPercent() { return bundleDiscountPercent_; }
    void setBundleDiscountPercent(const int& v) { bundleDiscountPercent_ = v; }
    const std::string& getBundleName() const { return bundleName_; }
    std::string& getBundleName() { return bundleName_; }
    void setBundleName(const std::string& v) { bundleName_ = v; }

protected:
    std::vector<Product*> items_; // товары в наборе
    int bundleDiscountPercent_ = 0; // скидка набора %
    std::string bundleName_; // название набора
};

} // namespace ecommerce

#endif // ECOMMERCE_BUNDLEDPRODUCT_H
