#ifndef POSTAL_FRAGILEMAIL_H
#define POSTAL_FRAGILEMAIL_H

#include <string>
#include <vector>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс FragileMail (наследник MailItem)
class FragileMail : public MailItem {
public:
    FragileMail() = default;
    virtual ~FragileMail() = default;
    Money calculatePostage() override;
    void specialHandling(const std::string& instr);
    bool validatePackaging() const;
    std::string describe() const;
    const std::string& getHandlingInstructions() const { return handlingInstructions_; }
    std::string& getHandlingInstructions() { return handlingInstructions_; }
    void setHandlingInstructions(const std::string& v) { handlingInstructions_ = v; }
    const int& getPackagingLevel() const { return packagingLevel_; }
    int& getPackagingLevel() { return packagingLevel_; }
    void setPackagingLevel(const int& v) { packagingLevel_ = v; }
    const std::vector<std::string>& getWarningLabels() const { return warningLabels_; }
    std::vector<std::string>& getWarningLabels() { return warningLabels_; }
    void setWarningLabels(const std::vector<std::string>& v) { warningLabels_ = v; }

protected:
    std::string handlingInstructions_; // инструкции по обработке
    int packagingLevel_ = 0; // уровень упаковки
    std::vector<std::string> warningLabels_; // предупреждающие метки
};

} // namespace postal

#endif // POSTAL_FRAGILEMAIL_H
