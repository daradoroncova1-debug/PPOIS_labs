#ifndef POSTAL_TRACKINGSYSTEM_H
#define POSTAL_TRACKINGSYSTEM_H

#include <algorithm>
#include <ctime>
#include <map>
#include <string>
#include <vector>

namespace postal {
    class TrackingEvent;
} // namespace postal


namespace postal {

// Класс TrackingSystem
class TrackingSystem {
public:
    TrackingSystem() = default;
    virtual ~TrackingSystem() = default;
    void logEvent(const std::string& trackingNumber, TrackingEvent* event);
    std::vector<TrackingEvent*> getHistory(const std::string& trackingNumber) const;
    std::string getCurrentStatus(const std::string& trackingNumber) const;
    void subscribe(const std::string& trackingNumber);
    void unsubscribe(const std::string& trackingNumber);
    std::string generateReport() const;
    std::map<std::string, std::vector<TrackingEvent*>> getEvents() const { return events_; }
    void setEvents(std::map<std::string, std::vector<TrackingEvent*>> v) { events_ = v; }
    const std::vector<std::string>& getSubscribers() const { return subscribers_; }
    std::vector<std::string>& getSubscribers() { return subscribers_; }
    void setSubscribers(const std::vector<std::string>& v) { subscribers_ = v; }
    const std::string& getSystemVersion() const { return systemVersion_; }
    std::string& getSystemVersion() { return systemVersion_; }
    void setSystemVersion(const std::string& v) { systemVersion_ = v; }
    const long long& getLastSync() const { return lastSync_; }
    long long& getLastSync() { return lastSync_; }
    void setLastSync(const long long& v) { lastSync_ = v; }

protected:
    std::map<std::string, std::vector<TrackingEvent*>> events_; // события по трек-номеру
    std::vector<std::string> subscribers_; // подписчики
    std::string systemVersion_; // версия
    long long lastSync_ = 0; // последняя синхр.
};

} // namespace postal

#endif // POSTAL_TRACKINGSYSTEM_H
