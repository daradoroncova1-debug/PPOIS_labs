#ifndef POSTAL_DELIVERYSTATUS_H
#define POSTAL_DELIVERYSTATUS_H

#include <ctime>
#include <string>
#include <vector>

namespace postal {
    class TrackingEvent;
} // namespace postal


namespace postal {

// Класс DeliveryStatus
class DeliveryStatus {
public:
    DeliveryStatus() = default;
    virtual ~DeliveryStatus() = default;
    void advance(const std::string& newStatus);
    void revert();
    std::string format() const;
    bool isTerminal() const;
    void logEvent(TrackingEvent* ev);
    const std::string& getCurrentStatus() const { return currentStatus_; }
    std::string& getCurrentStatus() { return currentStatus_; }
    void setCurrentStatus(const std::string& v) { currentStatus_ = v; }
    const std::vector<TrackingEvent*>& getHistory() const { return history_; }
    std::vector<TrackingEvent*>& getHistory() { return history_; }
    void setHistory(const std::vector<TrackingEvent*>& v) { history_ = v; }
    const long long& getLastUpdated() const { return lastUpdated_; }
    long long& getLastUpdated() { return lastUpdated_; }
    void setLastUpdated(const long long& v) { lastUpdated_ = v; }
    const bool& getSignatureRequired() const { return signatureRequired_; }
    bool& getSignatureRequired() { return signatureRequired_; }
    void setSignatureRequired(const bool& v) { signatureRequired_ = v; }

protected:
    std::string currentStatus_; // текущий статус
    std::vector<TrackingEvent*> history_; // история событий
    long long lastUpdated_ = 0; // unix-время
    bool signatureRequired_ = false; // требуется подпись
};

} // namespace postal

#endif // POSTAL_DELIVERYSTATUS_H
