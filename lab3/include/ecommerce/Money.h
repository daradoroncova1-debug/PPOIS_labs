#ifndef ECOMMERCE_MONEY_H
#define ECOMMERCE_MONEY_H

#include <cstdio>
#include <string>


namespace ecommerce {

// Класс Money
class Money {
public:
    Money() = default;
    explicit Money(long long amount, const std::string& currency, int precision) : amountMinor_(amount), currencyCode_(currency), precision_(precision) {}
    virtual ~Money() = default;
    Money add(const Money& other);
    Money subtract(const Money& other);
    Money convert(const std::string& targetCurrency, double rate) const;
    std::string format() const;
    bool isPositive() const;
    const long long& getAmountMinor() const { return amountMinor_; }
    long long& getAmountMinor() { return amountMinor_; }
    void setAmountMinor(const long long& v) { amountMinor_ = v; }
    const std::string& getCurrencyCode() const { return currencyCode_; }
    std::string& getCurrencyCode() { return currencyCode_; }
    void setCurrencyCode(const std::string& v) { currencyCode_ = v; }
    const int& getPrecision() const { return precision_; }
    int& getPrecision() { return precision_; }
    void setPrecision(const int& v) { precision_ = v; }

protected:
    long long amountMinor_ = 0; // сумма в минорных единицах (коп.)
    std::string currencyCode_; // ISO 4217 (RUB, BYN, USD...)
    int precision_ = 0; // число знаков после запятой
};

} // namespace ecommerce

#endif // ECOMMERCE_MONEY_H
