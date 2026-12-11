#ifndef POSTAL_POSTALTARIFF_H
#define POSTAL_POSTALTARIFF_H

#include <ctime>
#include <string>


namespace postal {

// Класс PostalTariff
class PostalTariff {
public:
    PostalTariff() = default;
    explicit PostalTariff(const std::string& id, const std::string& zone, long long grams, long long rate, long long from) : tariffId_(id), zone_(zone), weightBracketGrams_(grams), rateMinor_(rate), effectiveFrom_(from) {}
    virtual ~PostalTariff() = default;
    static PostalTariff lookup(const std::string& zone, long long grams);
    long long applyDiscount(int percent) const;
    std::string describe() const;
    bool validate() const;
    const std::string& getTariffId() const { return tariffId_; }
    std::string& getTariffId() { return tariffId_; }
    void setTariffId(const std::string& v) { tariffId_ = v; }
    const std::string& getZone() const { return zone_; }
    std::string& getZone() { return zone_; }
    void setZone(const std::string& v) { zone_ = v; }
    const long long& getWeightBracketGrams() const { return weightBracketGrams_; }
    long long& getWeightBracketGrams() { return weightBracketGrams_; }
    void setWeightBracketGrams(const long long& v) { weightBracketGrams_ = v; }
    const long long& getRateMinor() const { return rateMinor_; }
    long long& getRateMinor() { return rateMinor_; }
    void setRateMinor(const long long& v) { rateMinor_ = v; }
    const long long& getEffectiveFrom() const { return effectiveFrom_; }
    long long& getEffectiveFrom() { return effectiveFrom_; }
    void setEffectiveFrom(const long long& v) { effectiveFrom_ = v; }

protected:
    std::string tariffId_; // идентификатор тарифа
    std::string zone_; // зона
    long long weightBracketGrams_ = 0; // весовая вилка
    long long rateMinor_ = 0; // тариф в коп.
    long long effectiveFrom_ = 0; // дата вступления
};

} // namespace postal

#endif // POSTAL_POSTALTARIFF_H
