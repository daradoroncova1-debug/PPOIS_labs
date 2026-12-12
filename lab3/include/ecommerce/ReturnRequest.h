#ifndef ECOMMERCE_RETURNREQUEST_H
#define ECOMMERCE_RETURNREQUEST_H

#include <ctime>
#include <string>
#include <vector>

namespace ecommerce {
    class Manager;
    class Order;
    class OrderItem;
} // namespace ecommerce

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс ReturnRequest
class ReturnRequest {
public:
    ReturnRequest() = default;
    virtual ~ReturnRequest() = default;
    void submit();
    void approve(Manager* m);
    void reject(const std::string& r);
    long long processRefund();
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Order* getOrder() const { return order_; }
    void setOrder(Order* v) { order_ = v; }
    const std::string& getReason() const { return reason_; }
    std::string& getReason() { return reason_; }
    void setReason(const std::string& v) { reason_ = v; }
    const std::vector<OrderItem*>& getItems() const { return items_; }
    std::vector<OrderItem*>& getItems() { return items_; }
    void setItems(const std::vector<OrderItem*>& v) { items_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const Money& getRefundAmount() const { return refundAmount_; }
    Money& getRefundAmount() { return refundAmount_; }
    void setRefundAmount(const Money& v) { refundAmount_ = v; }
    const long long& getRequestedAt() const { return requestedAt_; }
    long long& getRequestedAt() { return requestedAt_; }
    void setRequestedAt(const long long& v) { requestedAt_ = v; }

protected:
    std::string id_; // идентификатор запроса
    Order* order_ = nullptr; // заказ
    std::string reason_; // причина возврата
    std::vector<OrderItem*> items_; // возвращаемые позиции
    std::string status_; // статус
    Money refundAmount_; // сумма возврата
    long long requestedAt_ = 0; // когда запрошен
};

} // namespace ecommerce

#endif // ECOMMERCE_RETURNREQUEST_H
