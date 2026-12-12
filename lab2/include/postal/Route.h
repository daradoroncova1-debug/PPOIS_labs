#ifndef POSTAL_ROUTE_H
#define POSTAL_ROUTE_H

#include <algorithm>
#include <string>
#include <vector>

#include "postal/Address.h"
#include "postal/GPSPosition.h"

namespace postal {

// Класс Route
class Route {
public:
    Route() = default;
    virtual ~Route() = default;
    void addStop(const Address& stop);
    double calculateDistance();
    void optimize();
    long long getEstimatedTime() const;
    std::string describe() const;
    const std::string& getRouteId() const { return routeId_; }
    std::string& getRouteId() { return routeId_; }
    void setRouteId(const std::string& v) { routeId_ = v; }
    const std::vector<Address>& getStops() const { return stops_; }
    std::vector<Address>& getStops() { return stops_; }
    void setStops(const std::vector<Address>& v) { stops_ = v; }
    const double& getDistance() const { return distance_; }
    double& getDistance() { return distance_; }
    void setDistance(const double& v) { distance_ = v; }
    void setEstimatedTime(const long long& v) { estimatedTime_ = v; }
    const std::vector<GPSPosition>& getCoordinates() const { return coordinates_; }
    std::vector<GPSPosition>& getCoordinates() { return coordinates_; }
    void setCoordinates(const std::vector<GPSPosition>& v) { coordinates_ = v; }

protected:
    std::string routeId_; // идентификатор
    std::vector<Address> stops_; // остановки
    double distance_ = 0.0; // дистанция, км
    long long estimatedTime_ = 0; // оценка времени, сек
    std::vector<GPSPosition> coordinates_; // координаты
};

} // namespace postal

#endif // POSTAL_ROUTE_H
