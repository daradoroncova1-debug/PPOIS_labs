#ifndef ECOMMERCE_CATEGORY_H
#define ECOMMERCE_CATEGORY_H

#include <algorithm>
#include <string>
#include <vector>

namespace ecommerce {
    class Category;
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс Category
class Category {
public:
    Category() = default;
    virtual ~Category() = default;
    void addProduct(Product* p);
    void removeProduct(const std::string& productId);
    std::vector<Category*> getSubcategories() const;
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    Category* getParent() const { return parent_; }
    void setParent(Category* v) { parent_ = v; }
    const std::vector<Product*>& getProducts() const { return products_; }
    std::vector<Product*>& getProducts() { return products_; }
    void setProducts(const std::vector<Product*>& v) { products_ = v; }
    const std::vector<std::string>& getAttributes() const { return attributes_; }
    std::vector<std::string>& getAttributes() { return attributes_; }
    void setAttributes(const std::vector<std::string>& v) { attributes_ = v; }

protected:
    std::string id_; // идентификатор
    std::string name_; // название
    Category* parent_ = nullptr; // родительская категория
    std::vector<Product*> products_; // товары
    std::vector<std::string> attributes_; // атрибуты
};

} // namespace ecommerce

#endif // ECOMMERCE_CATEGORY_H
