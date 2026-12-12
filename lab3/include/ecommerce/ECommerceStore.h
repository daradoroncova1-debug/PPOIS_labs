#ifndef ECOMMERCE_ECOMMERCESTORE_H
#define ECOMMERCE_ECOMMERCESTORE_H

#include <string>
#include <vector>

namespace ecommerce {
    class Cart;
    class Customer;
    class Manager;
    class PaymentMethod;
    class Product;
    class ReturnRequest;
    class Seller;
} // namespace ecommerce

#include "ecommerce/Order.h"
#include "ecommerce/Payment.h"

namespace ecommerce {

// Класс ECommerceStore
class ECommerceStore {
public:
    ECommerceStore() = default;
    explicit ECommerceStore(const std::string& name, const std::string& currency) : name_(name), currency_(currency) {}
    virtual ~ECommerceStore() = default;
    void registerCustomer(Customer* c);
    void addProduct(Product* p, Seller* s);
    Order* placeOrder(Customer* c, Cart* cart);
    Payment* processPayment(Order* o, PaymentMethod* pm);
    void manageReturns(ReturnRequest* req, Manager* m);
    std::string generateReport() const;
    std::vector<Product*> listProducts() const;
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::vector<Customer*>& getCustomers() const { return customers_; }
    std::vector<Customer*>& getCustomers() { return customers_; }
    void setCustomers(const std::vector<Customer*>& v) { customers_ = v; }
    const std::vector<Seller*>& getSellers() const { return sellers_; }
    std::vector<Seller*>& getSellers() { return sellers_; }
    void setSellers(const std::vector<Seller*>& v) { sellers_ = v; }
    const std::vector<Product*>& getProducts() const { return products_; }
    std::vector<Product*>& getProducts() { return products_; }
    void setProducts(const std::vector<Product*>& v) { products_ = v; }
    const std::vector<Order*>& getOrders() const { return orders_; }
    std::vector<Order*>& getOrders() { return orders_; }
    void setOrders(const std::vector<Order*>& v) { orders_ = v; }
    const std::string& getPaymentProcessor() const { return paymentProcessor_; }
    std::string& getPaymentProcessor() { return paymentProcessor_; }
    void setPaymentProcessor(const std::string& v) { paymentProcessor_ = v; }
    const std::string& getCurrency() const { return currency_; }
    std::string& getCurrency() { return currency_; }
    void setCurrency(const std::string& v) { currency_ = v; }

protected:
    std::string name_; // название магазина
    std::vector<Customer*> customers_; // клиенты
    std::vector<Seller*> sellers_; // продавцы
    std::vector<Product*> products_; // товары
    std::vector<Order*> orders_; // заказы
    std::string paymentProcessor_; // платёжный процессор
    std::string currency_; // валюта магазина
};

} // namespace ecommerce

#endif // ECOMMERCE_ECOMMERCESTORE_H
