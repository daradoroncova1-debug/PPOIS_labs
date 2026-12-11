#ifndef POSTAL_PACKAGE_H
#define POSTAL_PACKAGE_H

#include <string>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс Package (наследник MailItem)
class Package : public MailItem {
public:
    Package() = default;
    virtual ~Package() = default;
    Money calculatePostage() override;
    bool verifyContents() const;
    std::string describe() const;
    void signFor(const std::string& signature);
    const long long& getDeclaredValueMinor() const { return declaredValueMinor_; }
    long long& getDeclaredValueMinor() { return declaredValueMinor_; }
    void setDeclaredValueMinor(const long long& v) { declaredValueMinor_ = v; }
    const std::string& getDimensions() const { return dimensions_; }
    std::string& getDimensions() { return dimensions_; }
    void setDimensions(const std::string& v) { dimensions_ = v; }
    const bool& getIsLarge() const { return isLarge_; }
    bool& getIsLarge() { return isLarge_; }
    void setIsLarge(const bool& v) { isLarge_ = v; }
    const bool& getRequiresSignature() const { return requiresSignature_; }
    bool& getRequiresSignature() { return requiresSignature_; }
    void setRequiresSignature(const bool& v) { requiresSignature_ = v; }

protected:
    long long declaredValueMinor_ = 0; // объявленная ценность
    std::string dimensions_; // габариты
    bool isLarge_ = false; // крупногабаритное
    bool requiresSignature_ = false; // требуется подпись
};

} // namespace postal

#endif // POSTAL_PACKAGE_H
