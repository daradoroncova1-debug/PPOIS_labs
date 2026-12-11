#ifndef ECOMMERCE_SUPPLIER_H
#define ECOMMERCE_SUPPLIER_H

#include <string>
#include <vector>


namespace ecommerce {

// Класс Supplier
class Supplier {
public:
    Supplier() = default;
    virtual ~Supplier() = default;
    std::string placeOrder(const std::string& productId, long long qty);
    std::string trackOrder(const std::string& orderId) const;
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::string& getContactInfo() const { return contactInfo_; }
    std::string& getContactInfo() { return contactInfo_; }
    void setContactInfo(const std::string& v) { contactInfo_ = v; }
    const int& getLeadTimeDays() const { return leadTimeDays_; }
    int& getLeadTimeDays() { return leadTimeDays_; }
    void setLeadTimeDays(const int& v) { leadTimeDays_ = v; }
    const double& getRating() const { return rating_; }
    double& getRating() { return rating_; }
    void setRating(const double& v) { rating_ = v; }
    const std::vector<std::string>& getProductsSupplied() const { return productsSupplied_; }
    std::vector<std::string>& getProductsSupplied() { return productsSupplied_; }
    void setProductsSupplied(const std::vector<std::string>& v) { productsSupplied_ = v; }

protected:
    std::string id_; // идентификатор
    std::string name_; // название
    std::string contactInfo_; // контакты
    int leadTimeDays_ = 0; // срок поставки
    double rating_ = 0.0; // рейтинг
    std::vector<std::string> productsSupplied_; // поставляемые товары
};

} // namespace ecommerce

#endif // ECOMMERCE_SUPPLIER_H
