#ifndef POSTAL_TRACKINGNUMBER_H
#define POSTAL_TRACKINGNUMBER_H

#include <string>


namespace postal {

// Класс TrackingNumber
class TrackingNumber {
public:
    TrackingNumber() = default;
    explicit TrackingNumber(const std::string& code, const std::string& fmt, const std::string& cc, int checksum) : code_(code), format_(fmt), countryCode_(cc), checksum_(checksum) {}
    virtual ~TrackingNumber() = default;
    static TrackingNumber generate(const std::string& cc);
    bool validate() const;
    std::string parse() const;
    std::string format() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::string& getFormat() const { return format_; }
    std::string& getFormat() { return format_; }
    void setFormat(const std::string& v) { format_ = v; }
    const std::string& getCountryCode() const { return countryCode_; }
    std::string& getCountryCode() { return countryCode_; }
    void setCountryCode(const std::string& v) { countryCode_ = v; }
    const int& getChecksum() const { return checksum_; }
    int& getChecksum() { return checksum_; }
    void setChecksum(const int& v) { checksum_ = v; }

protected:
    std::string code_; // трек-номер
    std::string format_; // формат
    std::string countryCode_; // страна отправления
    int checksum_ = 0; // контрольная сумма
};

} // namespace postal

#endif // POSTAL_TRACKINGNUMBER_H
