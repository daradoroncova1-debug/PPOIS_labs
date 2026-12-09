#ifndef POSTAL_LETTER_H
#define POSTAL_LETTER_H

#include <algorithm>
#include <string>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс Letter (наследник MailItem)
class Letter : public MailItem {
public:
    Letter() = default;
    virtual ~Letter() = default;
    Money calculatePostage() override;
    void fold();
    void seal();
    bool validate() const override;
    std::string describe() const;
    const std::string& getContentType() const { return contentType_; }
    std::string& getContentType() { return contentType_; }
    void setContentType(const std::string& v) { contentType_ = v; }
    const std::string& getEnvelopeType() const { return envelopeType_; }
    std::string& getEnvelopeType() { return envelopeType_; }
    void setEnvelopeType(const std::string& v) { envelopeType_ = v; }
    const bool& getIsAirmail() const { return isAirmail_; }
    bool& getIsAirmail() { return isAirmail_; }
    void setIsAirmail(const bool& v) { isAirmail_ = v; }
    const int& getPageCount() const { return pageCount_; }
    int& getPageCount() { return pageCount_; }
    void setPageCount(const int& v) { pageCount_ = v; }

protected:
    std::string contentType_; // тип содержимого
    std::string envelopeType_; // тип конверта
    bool isAirmail_ = false; // авиа-письмо
    int pageCount_ = 0; // количество листов
};

} // namespace postal

#endif // POSTAL_LETTER_H
