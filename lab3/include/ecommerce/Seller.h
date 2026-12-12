#ifndef ECOMMERCE_SELLER_H
#define ECOMMERCE_SELLER_H

#include <algorithm>
#include <string>
#include <vector>

namespace ecommerce {
    class Product;
} // namespace ecommerce

#include "ecommerce/User.h"

namespace ecommerce {

// Класс Seller (наследник User)
class Seller : public User {
public:
    Seller() = default;
    virtual ~Seller() = default;
    void addProduct(Product* p);
    void updateProduct(const std::string& productId, Product* p);
    void removeProduct(const std::string& productId);
    long long calculateRevenue() const;
    void respondToReview(const std::string& reviewId, const std::string& message);
    const std::string& getStoreName() const { return storeName_; }
    std::string& getStoreName() { return storeName_; }
    void setStoreName(const std::string& v) { storeName_ = v; }
    const std::vector<Product*>& getProducts() const { return products_; }
    std::vector<Product*>& getProducts() { return products_; }
    void setProducts(const std::vector<Product*>& v) { products_ = v; }
    const double& getRating() const { return rating_; }
    double& getRating() { return rating_; }
    void setRating(const double& v) { rating_ = v; }
    const long long& getTotalSales() const { return totalSales_; }
    long long& getTotalSales() { return totalSales_; }
    void setTotalSales(const long long& v) { totalSales_ = v; }
    const bool& getVerified() const { return verified_; }
    bool& getVerified() { return verified_; }
    void setVerified(const bool& v) { verified_ = v; }

protected:
    std::string storeName_; // название магазина
    std::vector<Product*> products_; // товары продавца
    double rating_ = 0.0; // рейтинг продавца
    long long totalSales_ = 0; // всего продаж
    bool verified_ = false; // верифицирован
};

} // namespace ecommerce

#endif // ECOMMERCE_SELLER_H
