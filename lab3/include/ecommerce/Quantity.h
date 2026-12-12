#ifndef ECOMMERCE_QUANTITY_H
#define ECOMMERCE_QUANTITY_H

#include <string>


namespace ecommerce {

// Класс Quantity
class Quantity {
public:
    Quantity() = default;
    explicit Quantity(long long amount, const std::string& unit) : amount_(amount), unit_(unit), reserved_(0) {}
    virtual ~Quantity() = default;
    Quantity add(const Quantity& other);
    Quantity subtract(const Quantity& other) const;
    long long toInt() const;
    bool isZero() const;
    std::string format() const;
    const long long& getAmount() const { return amount_; }
    long long& getAmount() { return amount_; }
    void setAmount(const long long& v) { amount_ = v; }
    const std::string& getUnit() const { return unit_; }
    std::string& getUnit() { return unit_; }
    void setUnit(const std::string& v) { unit_ = v; }
    const long long& getReserved() const { return reserved_; }
    long long& getReserved() { return reserved_; }
    void setReserved(const long long& v) { reserved_ = v; }

protected:
    long long amount_ = 0; // количество
    std::string unit_; // единица (pcs, kg, l)
    long long reserved_ = 0; // зарезервировано в заказах
};

} // namespace ecommerce

#endif // ECOMMERCE_QUANTITY_H
