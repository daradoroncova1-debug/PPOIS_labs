#ifndef ECOMMERCE_SHIPMENT_H
#define ECOMMERCE_SHIPMENT_H

#include <ctime>
#include <string>

namespace ecommerce {
    class Order;
} // namespace ecommerce


namespace ecommerce {

// Класс Shipment
class Shipment {
public:
    Shipment() = default;
    virtual ~Shipment() = default;
    void ship();
    void updateStatus(const std::string& newStatus);
    void deliver();
    void markLost(const std::string& reason);
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    Order* getOrder() const { return order_; }
    void setOrder(Order* v) { order_ = v; }
    const std::string& getCarrier() const { return carrier_; }
    std::string& getCarrier() { return carrier_; }
    void setCarrier(const std::string& v) { carrier_ = v; }
    const std::string& getTrackingNumber() const { return trackingNumber_; }
    std::string& getTrackingNumber() { return trackingNumber_; }
    void setTrackingNumber(const std::string& v) { trackingNumber_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }
    const long long& getEstimatedDelivery() const { return estimatedDelivery_; }
    long long& getEstimatedDelivery() { return estimatedDelivery_; }
    void setEstimatedDelivery(const long long& v) { estimatedDelivery_ = v; }
    const long long& getShippedAt() const { return shippedAt_; }
    long long& getShippedAt() { return shippedAt_; }
    void setShippedAt(const long long& v) { shippedAt_ = v; }
    const long long& getDeliveredAt() const { return deliveredAt_; }
    long long& getDeliveredAt() { return deliveredAt_; }
    void setDeliveredAt(const long long& v) { deliveredAt_ = v; }

protected:
    std::string id_; // идентификатор отправления
    Order* order_ = nullptr; // заказ
    std::string carrier_; // перевозчик
    std::string trackingNumber_; // трек-номер
    std::string status_; // статус
    long long estimatedDelivery_ = 0; // ожидаемая доставка
    long long shippedAt_ = 0; // когда отправлено
    long long deliveredAt_ = 0; // когда доставлено
};

} // namespace ecommerce

#endif // ECOMMERCE_SHIPMENT_H
