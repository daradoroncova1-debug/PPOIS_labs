#ifndef ECOMMERCE_ORDER_H
#define ECOMMERCE_ORDER_H

#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class Customer;
    class OrderItem;
    class Payment;
    class Shipment;
} // namespace ecommerce

#include "ecommerce/Address.h"
#include "ecommerce/Money.h"
#include "ecommerce/ReturnRequest.h"

namespace ecommerce {

// Класс Order
class Order {
public:
    Order() = default;
    virtual ~Order() = default;
    void confirm();
    void cancel();
    void ship(Shipment* s);
    void deliver();
    ReturnRequest* requestReturn(const std::vector<OrderItem*>& items);
    std::string track() const;
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Customer* getCustomer() const { return customer_; }
    void setCustomer(Customer* v) { customer_ = v; }
    const std::vector<OrderItem*>& getItems() const { return items_; }
    std::vector<OrderItem*>& getItems() { return items_; }
    void setItems(const std::vector<OrderItem*>& v) { items_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const Money& getTotalAmount() const { return totalAmount_; }
    Money& getTotalAmount() { return totalAmount_; }
    void setTotalAmount(const Money& v) { totalAmount_ = v; }
    const Address& getShippingAddress() const { return shippingAddress_; }
    Address& getShippingAddress() { return shippingAddress_; }
    void setShippingAddress(const Address& v) { shippingAddress_ = v; }
    const Address& getBillingAddress() const { return billingAddress_; }
    Address& getBillingAddress() { return billingAddress_; }
    void setBillingAddress(const Address& v) { billingAddress_ = v; }
    Payment* getPayment() const { return payment_; }
    void setPayment(Payment* v) { payment_ = v; }
    const long long& getPlacedAt() const { return placedAt_; }
    long long& getPlacedAt() { return placedAt_; }
    void setPlacedAt(const long long& v) { placedAt_ = v; }
    const long long& getShippedAt() const { return shippedAt_; }
    long long& getShippedAt() { return shippedAt_; }
    void setShippedAt(const long long& v) { shippedAt_ = v; }
    const long long& getDeliveredAt() const { return deliveredAt_; }
    long long& getDeliveredAt() { return deliveredAt_; }
    void setDeliveredAt(const long long& v) { deliveredAt_ = v; }

protected:
    std::string id_; // идентификатор заказа
    Customer* customer_ = nullptr; // клиент
    std::vector<OrderItem*> items_; // позиции заказа
    std::string status_; // статус
    Money totalAmount_; // итого
    Address shippingAddress_; // адрес доставки
    Address billingAddress_; // адрес оплаты
    Payment* payment_ = nullptr; // платёж
    long long placedAt_ = 0; // когда размещён
    long long shippedAt_ = 0; // когда отправлен
    long long deliveredAt_ = 0; // когда доставлен
};

} // namespace ecommerce

#endif // ECOMMERCE_ORDER_H
