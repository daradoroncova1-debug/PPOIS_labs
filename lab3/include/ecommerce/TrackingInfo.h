#ifndef ECOMMERCE_TRACKINGINFO_H
#define ECOMMERCE_TRACKINGINFO_H

#include <ctime>
#include <string>
#include <vector>

#include "ecommerce/GPSPosition.h"

namespace ecommerce {

// Класс TrackingInfo
class TrackingInfo {
public:
    TrackingInfo() = default;
    virtual ~TrackingInfo() = default;
    void addEvent(const std::string& event, const GPSPosition& location);
    std::string getCurrentStatus() const;
    long long estimateDelivery() const;
    std::string describe() const;
    const std::string& getTrackingNumber() const { return trackingNumber_; }
    std::string& getTrackingNumber() { return trackingNumber_; }
    void setTrackingNumber(const std::string& v) { trackingNumber_ = v; }
    const std::vector<std::string>& getEvents() const { return events_; }
    std::vector<std::string>& getEvents() { return events_; }
    void setEvents(const std::vector<std::string>& v) { events_ = v; }
    const GPSPosition& getCurrentLocation() const { return currentLocation_; }
    GPSPosition& getCurrentLocation() { return currentLocation_; }
    void setCurrentLocation(const GPSPosition& v) { currentLocation_ = v; }
    const long long& getLastUpdate() const { return lastUpdate_; }
    long long& getLastUpdate() { return lastUpdate_; }
    void setLastUpdate(const long long& v) { lastUpdate_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }

protected:
    std::string trackingNumber_; // трек-номер
    std::vector<std::string> events_; // история событий
    GPSPosition currentLocation_; // текущая позиция
    long long lastUpdate_ = 0; // последнее обновление
    std::string status_; // статус
};

} // namespace ecommerce

#endif // ECOMMERCE_TRACKINGINFO_H
