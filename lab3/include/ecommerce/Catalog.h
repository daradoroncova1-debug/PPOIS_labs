#ifndef ECOMMERCE_CATALOG_H
#define ECOMMERCE_CATALOG_H

#include <algorithm>
#include <string>
#include <vector>

namespace ecommerce {
    class Category;
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс Catalog
class Catalog {
public:
    Catalog() = default;
    virtual ~Catalog() = default;
    void addCategory(Category* c);
    void removeCategory(const std::string& catId);
    std::vector<Product*> listProducts() const;
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::vector<Category*>& getCategories() const { return categories_; }
    std::vector<Category*>& getCategories() { return categories_; }
    void setCategories(const std::vector<Category*>& v) { categories_ = v; }
    const std::vector<std::string>& getFeaturedProductIds() const { return featuredProductIds_; }
    std::vector<std::string>& getFeaturedProductIds() { return featuredProductIds_; }
    void setFeaturedProductIds(const std::vector<std::string>& v) { featuredProductIds_ = v; }
    Product* getFeaturedProduct() const { return featuredProduct_; }
    void setFeaturedProduct(Product* v) { featuredProduct_ = v; }

protected:
    std::string id_; // идентификатор каталога
    std::string name_; // название каталога
    std::vector<Category*> categories_; // категории
    std::vector<std::string> featuredProductIds_; // рекомендуемые товары
    Product* featuredProduct_ = nullptr; // рекомендуемый товар (указатель для forward-decl)
};

} // namespace ecommerce

#endif // ECOMMERCE_CATALOG_H
