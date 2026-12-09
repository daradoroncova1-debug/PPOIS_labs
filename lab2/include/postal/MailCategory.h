#ifndef POSTAL_MAILCATEGORY_H
#define POSTAL_MAILCATEGORY_H

#include <string>


namespace postal {

// Класс MailCategory
class MailCategory {
public:
    MailCategory() = default;
    explicit MailCategory(const std::string& name, long long baseRate, long long maxWeight, const std::string& code) : name_(name), baseRateMinor_(baseRate), maxWeightGrams_(maxWeight), code_(code) {}
    virtual ~MailCategory() = default;
    long long calculateRate(long long grams) const;
    std::string describe() const;
    bool isWithinCategory(long long grams) const;
    std::string formatCode() const;
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const long long& getBaseRateMinor() const { return baseRateMinor_; }
    long long& getBaseRateMinor() { return baseRateMinor_; }
    void setBaseRateMinor(const long long& v) { baseRateMinor_ = v; }
    const long long& getMaxWeightGrams() const { return maxWeightGrams_; }
    long long& getMaxWeightGrams() { return maxWeightGrams_; }
    void setMaxWeightGrams(const long long& v) { maxWeightGrams_ = v; }
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }

protected:
    std::string name_; // название категории
    long long baseRateMinor_ = 0; // базовый тариф в коп.
    long long maxWeightGrams_ = 0; // максимальный вес
    std::string code_; // код
};

} // namespace postal

#endif // POSTAL_MAILCATEGORY_H
