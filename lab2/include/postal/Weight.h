#ifndef POSTAL_WEIGHT_H
#define POSTAL_WEIGHT_H

#include <string>


namespace postal {

// Класс Weight
class Weight {
public:
    Weight() = default;
    explicit Weight(long long grams, const std::string& unit, long long tare) : grams_(grams), unit_(unit), tareWeight_(tare) {}
    virtual ~Weight() = default;
    Weight add(const Weight& other);
    double toKilograms() const;
    double toPounds() const;
    bool isHeavy(long long thresholdGrams) const;
    std::string category() const;
    const long long& getGrams() const { return grams_; }
    long long& getGrams() { return grams_; }
    void setGrams(const long long& v) { grams_ = v; }
    const std::string& getUnit() const { return unit_; }
    std::string& getUnit() { return unit_; }
    void setUnit(const std::string& v) { unit_ = v; }
    const long long& getTareWeight() const { return tareWeight_; }
    long long& getTareWeight() { return tareWeight_; }
    void setTareWeight(const long long& v) { tareWeight_ = v; }

protected:
    long long grams_ = 0; // масса в граммах
    std::string unit_; // единица измерения (g)
    long long tareWeight_ = 0; // масса тары
};

} // namespace postal

#endif // POSTAL_WEIGHT_H
