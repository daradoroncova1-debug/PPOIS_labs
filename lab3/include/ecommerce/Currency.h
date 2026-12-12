#ifndef ECOMMERCE_CURRENCY_H
#define ECOMMERCE_CURRENCY_H

#include <string>

namespace ecommerce {
    class Currency;
} // namespace ecommerce

#include "ecommerce/Money.h"

namespace ecommerce {

// Класс Currency
class Currency {
public:
    Currency() = default;
    virtual ~Currency() = default;
    Money convert(const Money& amount, const Currency& target) const;
    std::string format(long long amount) const;
    std::string describe() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::string& getSymbol() const { return symbol_; }
    std::string& getSymbol() { return symbol_; }
    void setSymbol(const std::string& v) { symbol_ = v; }
    const double& getExchangeRate() const { return exchangeRate_; }
    double& getExchangeRate() { return exchangeRate_; }
    void setExchangeRate(const double& v) { exchangeRate_ = v; }
    const long long& getLastUpdated() const { return lastUpdated_; }
    long long& getLastUpdated() { return lastUpdated_; }
    void setLastUpdated(const long long& v) { lastUpdated_ = v; }

protected:
    std::string code_; // код валюты
    std::string symbol_; // символ
    double exchangeRate_ = 0.0; // курс к базовой
    long long lastUpdated_ = 0; // последнее обновление
};

} // namespace ecommerce

#endif // ECOMMERCE_CURRENCY_H
