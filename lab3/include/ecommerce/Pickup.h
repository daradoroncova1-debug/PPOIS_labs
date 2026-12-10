#ifndef ECOMMERCE_PICKUP_H
#define ECOMMERCE_PICKUP_H

#include <string>

#include "ecommerce/Address.h"
#include "ecommerce/ShippingMethod.h"

namespace ecommerce {

// Класс Pickup (наследник ShippingMethod)
class Pickup : public ShippingMethod {
public:
    Pickup() = default;
    virtual ~Pickup() = default;
    long long calculateRate(long long weight) const override;
    bool schedulePickup(long long slot);
    std::string describe() const override;
    const Address& getStoreLocation() const { return storeLocation_; }
    Address& getStoreLocation() { return storeLocation_; }
    void setStoreLocation(const Address& v) { storeLocation_ = v; }
    const long long& getReadyAt() const { return readyAt_; }
    long long& getReadyAt() { return readyAt_; }
    void setReadyAt(const long long& v) { readyAt_ = v; }

protected:
    Address storeLocation_; // адрес магазина
    long long readyAt_ = 0; // когда готов к выдаче
};

} // namespace ecommerce

#endif // ECOMMERCE_PICKUP_H
