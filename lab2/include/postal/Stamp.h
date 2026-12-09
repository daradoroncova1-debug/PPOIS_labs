#ifndef POSTAL_STAMP_H
#define POSTAL_STAMP_H

#include <string>
#include <vector>

namespace postal {
    class Stamp;
} // namespace postal


namespace postal {

// Класс Stamp
class Stamp {
public:
    Stamp() = default;
    explicit Stamp(long long denom, const std::string& series, int year, const std::string& country, const std::string& sn) : denominationMinor_(denom), series_(series), issueYear_(year), country_(country), serialNumber_(sn) {}
    virtual ~Stamp() = default;
    bool apply(long long requiredAmount);
    bool isValid() const;
    static long long calculateTotal(const std::vector<Stamp*>& stamps);
    std::string describe() const;
    void cancel();
    const long long& getDenominationMinor() const { return denominationMinor_; }
    long long& getDenominationMinor() { return denominationMinor_; }
    void setDenominationMinor(const long long& v) { denominationMinor_ = v; }
    const std::string& getSeries() const { return series_; }
    std::string& getSeries() { return series_; }
    void setSeries(const std::string& v) { series_ = v; }
    const int& getIssueYear() const { return issueYear_; }
    int& getIssueYear() { return issueYear_; }
    void setIssueYear(const int& v) { issueYear_ = v; }
    const std::string& getCountry() const { return country_; }
    std::string& getCountry() { return country_; }
    void setCountry(const std::string& v) { country_ = v; }
    const std::string& getSerialNumber() const { return serialNumber_; }
    std::string& getSerialNumber() { return serialNumber_; }
    void setSerialNumber(const std::string& v) { serialNumber_ = v; }

protected:
    long long denominationMinor_ = 0; // номинал в коп.
    std::string series_; // серия марки
    int issueYear_ = 0; // год выпуска
    std::string country_; // страна
    std::string serialNumber_; // серийный номер
};

} // namespace postal

#endif // POSTAL_STAMP_H
