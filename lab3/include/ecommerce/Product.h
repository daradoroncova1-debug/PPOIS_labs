#ifndef ECOMMERCE_PRODUCT_H
#define ECOMMERCE_PRODUCT_H

#include <string>
#include <vector>

namespace ecommerce {
    class Category;
    class Seller;
} // namespace ecommerce

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс Product — АБСТРАКТНЫЙ
class Product {
public:
    Product() = default;
    virtual ~Product() = default;
    virtual Money calculateFinalPrice() = 0;
    Money applyDiscount(int percent);
    long long updateStock(long long delta);
    std::string getAvailability() const;
    virtual std::string describe() const;
    virtual bool validate() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::string& getDescription() const { return description_; }
    std::string& getDescription() { return description_; }
    void setDescription(const std::string& v) { description_ = v; }
    const Money& getPrice() const { return price_; }
    Money& getPrice() { return price_; }
    void setPrice(const Money& v) { price_ = v; }
    Seller* getSeller() const { return seller_; }
    void setSeller(Seller* v) { seller_ = v; }
    Category* getCategory() const { return category_; }
    void setCategory(Category* v) { category_ = v; }
    const long long& getInStock() const { return inStock_; }
    long long& getInStock() { return inStock_; }
    void setInStock(const long long& v) { inStock_ = v; }
    const double& getRating() const { return rating_; }
    double& getRating() { return rating_; }
    void setRating(const double& v) { rating_ = v; }
    const std::vector<std::string>& getAttributes() const { return attributes_; }
    std::vector<std::string>& getAttributes() { return attributes_; }
    void setAttributes(const std::vector<std::string>& v) { attributes_ = v; }

protected:
    std::string id_; // идентификатор товара
    std::string name_; // название
    std::string description_; // описание
    Money price_; // базовая цена
    Seller* seller_ = nullptr; // продавец
    Category* category_ = nullptr; // категория
    long long inStock_ = 0; // доступно на складе
    double rating_ = 0.0; // рейтинг 0..5
    std::vector<std::string> attributes_; // атрибуты товара
};

} // namespace ecommerce

#endif // ECOMMERCE_PRODUCT_H
