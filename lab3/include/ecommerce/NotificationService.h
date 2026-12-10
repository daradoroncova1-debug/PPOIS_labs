#ifndef ECOMMERCE_NOTIFICATIONSERVICE_H
#define ECOMMERCE_NOTIFICATIONSERVICE_H

#include <algorithm>
#include <string>
#include <vector>


namespace ecommerce {

// Класс NotificationService
class NotificationService {
public:
    NotificationService() = default;
    virtual ~NotificationService() = default;
    void notify(const std::string& userId, const std::string& message);
    void subscribe(const std::string& channel);
    void unsubscribe(const std::string& channel);
    std::string logActivity() const;
    const std::vector<std::string>& getChannels() const { return channels_; }
    std::vector<std::string>& getChannels() { return channels_; }
    void setChannels(const std::vector<std::string>& v) { channels_ = v; }
    const std::vector<std::string>& getSubscribers() const { return subscribers_; }
    std::vector<std::string>& getSubscribers() { return subscribers_; }
    void setSubscribers(const std::vector<std::string>& v) { subscribers_ = v; }
    const long long& getSentCount() const { return sentCount_; }
    long long& getSentCount() { return sentCount_; }
    void setSentCount(const long long& v) { sentCount_ = v; }
    const long long& getFailedCount() const { return failedCount_; }
    long long& getFailedCount() { return failedCount_; }
    void setFailedCount(const long long& v) { failedCount_ = v; }

protected:
    std::vector<std::string> channels_; // каналы
    std::vector<std::string> subscribers_; // подписчики
    long long sentCount_ = 0; // отправлено
    long long failedCount_ = 0; // ошибок
};

} // namespace ecommerce

#endif // ECOMMERCE_NOTIFICATIONSERVICE_H
