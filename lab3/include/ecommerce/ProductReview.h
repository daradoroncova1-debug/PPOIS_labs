#ifndef ECOMMERCE_PRODUCTREVIEW_H
#define ECOMMERCE_PRODUCTREVIEW_H

#include <string>

namespace ecommerce {
    class Customer;
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс ProductReview
class ProductReview {
public:
    ProductReview() = default;
    virtual ~ProductReview() = default;
    void edit(const std::string& newComment);
    void markHelpful();
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Product* getProduct() const { return product_; }
    void setProduct(Product* v) { product_ = v; }
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const int& getRating() const { return rating_; }
    int& getRating() { return rating_; }
    void setRating(const int& v) { rating_ = v; }
    const std::string& getComment() const { return comment_; }
    std::string& getComment() { return comment_; }
    void setComment(const std::string& v) { comment_ = v; }
    const long long& getCreatedAt() const { return createdAt_; }
    long long& getCreatedAt() { return createdAt_; }
    void setCreatedAt(const long long& v) { createdAt_ = v; }
    const bool& getVerified() const { return verified_; }
    bool& getVerified() { return verified_; }
    void setVerified(const bool& v) { verified_ = v; }
    const long long& getHelpfulCount() const { return helpfulCount_; }
    long long& getHelpfulCount() { return helpfulCount_; }
    void setHelpfulCount(const long long& v) { helpfulCount_ = v; }

protected:
    std::string id_; // идентификатор
    Product* product_ = nullptr; // товар
    Customer* customer_ = nullptr; // автор
    int rating_ = 0; // оценка 1..5
    std::string comment_; // комментарий
    long long createdAt_ = 0; // создан
    bool verified_ = false; // верифицирована покупка
    long long helpfulCount_ = 0; // отметок «полезно»
};

} // namespace ecommerce

#endif // ECOMMERCE_PRODUCTREVIEW_H
