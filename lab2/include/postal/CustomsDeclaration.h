#ifndef POSTAL_CUSTOMSDECLARATION_H
#define POSTAL_CUSTOMSDECLARATION_H

#include <string>


namespace postal {

// Класс CustomsDeclaration
class CustomsDeclaration {
public:
    CustomsDeclaration() = default;
    virtual ~CustomsDeclaration() = default;
    void declare(const std::string& contents, long long value);
    long long applyTariff(double rate);
    bool validate() const;
    long long totalWithTariff() const;
    std::string describe() const;
    const std::string& getContents() const { return contents_; }
    std::string& getContents() { return contents_; }
    void setContents(const std::string& v) { contents_ = v; }
    const long long& getDeclaredValueMinor() const { return declaredValueMinor_; }
    long long& getDeclaredValueMinor() { return declaredValueMinor_; }
    void setDeclaredValueMinor(const long long& v) { declaredValueMinor_ = v; }
    const std::string& getOriginCountry() const { return originCountry_; }
    std::string& getOriginCountry() { return originCountry_; }
    void setOriginCountry(const std::string& v) { originCountry_ = v; }
    const std::string& getDestinationCountry() const { return destinationCountry_; }
    std::string& getDestinationCountry() { return destinationCountry_; }
    void setDestinationCountry(const std::string& v) { destinationCountry_ = v; }
    const double& getTariff() const { return tariff_; }
    double& getTariff() { return tariff_; }
    void setTariff(const double& v) { tariff_ = v; }

protected:
    std::string contents_; // содержимое
    long long declaredValueMinor_ = 0; // заявленная стоимость
    std::string originCountry_; // страна отправления
    std::string destinationCountry_; // страна назначения
    double tariff_ = 0.0; // тариф (доля стоимости)
};

} // namespace postal

#endif // POSTAL_CUSTOMSDECLARATION_H
