#ifndef POSTAL_POSTCARD_H
#define POSTAL_POSTCARD_H

#include <string>

namespace postal {
    class Stamp;
} // namespace postal

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс Postcard (наследник MailItem)
class Postcard : public MailItem {
public:
    Postcard() = default;
    virtual ~Postcard() = default;
    Money calculatePostage() override;
    void applyStamp(Stamp& stamp);
    std::string describe() const;
    std::string formatMessage() const;
    const std::string& getImageUrl() const { return imageUrl_; }
    std::string& getImageUrl() { return imageUrl_; }
    void setImageUrl(const std::string& v) { imageUrl_ = v; }
    const std::string& getMessage() const { return message_; }
    std::string& getMessage() { return message_; }
    void setMessage(const std::string& v) { message_ = v; }
    const std::string& getSize() const { return size_; }
    std::string& getSize() { return size_; }
    void setSize(const std::string& v) { size_ = v; }
    const bool& getHasStamp() const { return hasStamp_; }
    bool& getHasStamp() { return hasStamp_; }
    void setHasStamp(const bool& v) { hasStamp_ = v; }

protected:
    std::string imageUrl_; // изображение
    std::string message_; // сообщение
    std::string size_; // размер
    bool hasStamp_ = false; // есть марка
};

} // namespace postal

#endif // POSTAL_POSTCARD_H
