#ifndef POSTAL_INTERNATIONALMAIL_H
#define POSTAL_INTERNATIONALMAIL_H

#include <string>

namespace postal {
    class CustomsOfficer;
} // namespace postal

#include "postal/CustomsDeclaration.h"
#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс InternationalMail (наследник MailItem)
class InternationalMail : public MailItem {
public:
    InternationalMail() = default;
    virtual ~InternationalMail() = default;
    Money calculatePostage() override;
    long long calculateInternationalFee() const;
    void passCustoms(CustomsOfficer& officer);
    bool validateCustoms() const;
    std::string describe() const;
    const CustomsDeclaration& getCustoms() const { return customs_; }
    CustomsDeclaration& getCustoms() { return customs_; }
    void setCustoms(const CustomsDeclaration& v) { customs_ = v; }
    const std::string& getOriginCountry() const { return originCountry_; }
    std::string& getOriginCountry() { return originCountry_; }
    void setOriginCountry(const std::string& v) { originCountry_ = v; }
    const std::string& getDestCountry() const { return destCountry_; }
    std::string& getDestCountry() { return destCountry_; }
    void setDestCountry(const std::string& v) { destCountry_ = v; }
    const bool& getRequiresCustoms() const { return requiresCustoms_; }
    bool& getRequiresCustoms() { return requiresCustoms_; }
    void setRequiresCustoms(const bool& v) { requiresCustoms_ = v; }

protected:
    CustomsDeclaration customs_; // таможенная декларация
    std::string originCountry_; // страна отправления
    std::string destCountry_; // страна назначения
    bool requiresCustoms_ = false; // требуется таможня
};

} // namespace postal

#endif // POSTAL_INTERNATIONALMAIL_H
