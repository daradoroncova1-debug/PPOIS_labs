#ifndef ECOMMERCE_ZIPCODE_H
#define ECOMMERCE_ZIPCODE_H

#include <cctype>
#include <string>


namespace ecommerce {

// Класс ZipCode
class ZipCode {
public:
    ZipCode() = default;
    explicit ZipCode(const std::string& code, const std::string& cc, const std::string& fmt) : code_(code), countryCode_(cc), formatPattern_(fmt) {}
    virtual ~ZipCode() = default;
    bool validate() const;
    std::string format() const;
    bool matchesCountry(const std::string& cc) const;
    static ZipCode parse(const std::string& raw, const std::string& cc);
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::string& getCountryCode() const { return countryCode_; }
    std::string& getCountryCode() { return countryCode_; }
    void setCountryCode(const std::string& v) { countryCode_ = v; }
    const std::string& getFormatPattern() const { return formatPattern_; }
    std::string& getFormatPattern() { return formatPattern_; }
    void setFormatPattern(const std::string& v) { formatPattern_ = v; }

protected:
    std::string code_; // почтовый индекс
    std::string countryCode_; // ISO 3166-1 alpha-2
    std::string formatPattern_; // шаблон (например NNNNNN)
};

} // namespace ecommerce

#endif // ECOMMERCE_ZIPCODE_H
