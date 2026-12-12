#ifndef ECOMMERCE_GPSPOSITION_H
#define ECOMMERCE_GPSPOSITION_H

#include <cmath>
#include <cstdio>
#include <string>

namespace ecommerce {
    class GPSPosition;
} // namespace ecommerce


namespace ecommerce {

// Класс GPSPosition
class GPSPosition {
public:
    GPSPosition() = default;
    explicit GPSPosition(double lat, double lon, double acc, long long ts) : latitude_(lat), longitude_(lon), accuracyMeters_(acc), timestamp_(ts) {}
    virtual ~GPSPosition() = default;
    double distanceTo(const GPSPosition& other) const;
    bool isValid() const;
    std::string toString() const;
    double bearingTo(const GPSPosition& other) const;
    const double& getLatitude() const { return latitude_; }
    double& getLatitude() { return latitude_; }
    void setLatitude(const double& v) { latitude_ = v; }
    const double& getLongitude() const { return longitude_; }
    double& getLongitude() { return longitude_; }
    void setLongitude(const double& v) { longitude_ = v; }
    const double& getAccuracyMeters() const { return accuracyMeters_; }
    double& getAccuracyMeters() { return accuracyMeters_; }
    void setAccuracyMeters(const double& v) { accuracyMeters_ = v; }
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }

protected:
    double latitude_ = 0.0; // широта
    double longitude_ = 0.0; // долгота
    double accuracyMeters_ = 0.0; // точность в метрах
    long long timestamp_ = 0; // unix-время
};

} // namespace ecommerce

#endif // ECOMMERCE_GPSPOSITION_H
