#ifndef ECOMMERCE_TAX_H
#define ECOMMERCE_TAX_H

#include <string>


namespace ecommerce {

// Класс Tax
class Tax {
public:
    Tax() = default;
    virtual ~Tax() = default;
    long long calculate(long long amount) const;
    std::string describe() const;
    const std::string& getJurisdiction() const { return jurisdiction_; }
    std::string& getJurisdiction() { return jurisdiction_; }
    void setJurisdiction(const std::string& v) { jurisdiction_ = v; }
    const double& getRate() const { return rate_; }
    double& getRate() { return rate_; }
    void setRate(const double& v) { rate_ = v; }
    const std::string& getType() const { return type_; }
    std::string& getType() { return type_; }
    void setType(const std::string& v) { type_ = v; }
    const long long& getThreshold() const { return threshold_; }
    long long& getThreshold() { return threshold_; }
    void setThreshold(const long long& v) { threshold_ = v; }

protected:
    std::string jurisdiction_; // юрисдикция
    double rate_ = 0.0; // ставка (доля)
    std::string type_; // тип налога
    long long threshold_ = 0; // порог
};

} // namespace ecommerce

#endif // ECOMMERCE_TAX_H
