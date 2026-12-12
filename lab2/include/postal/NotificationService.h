#ifndef POSTAL_NOTIFICATIONSERVICE_H
#define POSTAL_NOTIFICATIONSERVICE_H

#include <string>
#include <vector>

namespace postal {
    class Address;
    class Recipient;
    class Sender;
} // namespace postal


namespace postal {

// Класс NotificationService
class NotificationService {
public:
    NotificationService() = default;
    virtual ~NotificationService() = default;
    void notifySender(Sender* s, const std::string& event);
    void notifyRecipient(Recipient* r, const std::string& event);
    bool sendSMS(const std::string& phone, const std::string& message);
    bool sendLetter(const Address& addr, const std::string& message);
    std::string logActivity() const;
    const std::vector<std::string>& getChannels() const { return channels_; }
    std::vector<std::string>& getChannels() { return channels_; }
    void setChannels(const std::vector<std::string>& v) { channels_ = v; }
    const long long& getPendingNotifications() const { return pendingNotifications_; }
    long long& getPendingNotifications() { return pendingNotifications_; }
    void setPendingNotifications(const long long& v) { pendingNotifications_ = v; }
    const long long& getSentCount() const { return sentCount_; }
    long long& getSentCount() { return sentCount_; }
    void setSentCount(const long long& v) { sentCount_ = v; }
    const long long& getFailedCount() const { return failedCount_; }
    long long& getFailedCount() { return failedCount_; }
    void setFailedCount(const long long& v) { failedCount_ = v; }

protected:
    std::vector<std::string> channels_; // каналы
    long long pendingNotifications_ = 0; // ожидающие
    long long sentCount_ = 0; // отправлено
    long long failedCount_ = 0; // ошибок
};

} // namespace postal

#endif // POSTAL_NOTIFICATIONSERVICE_H
