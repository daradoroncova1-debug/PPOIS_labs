#include "ecommerce/GPSPosition.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

double GPSPosition::distanceTo(const GPSPosition& other) const {
    double dLat = (other.latitude_ - latitude_) * 111320.0; double dLon = (other.longitude_ - longitude_) * 111320.0 * std::cos(latitude_ * 3.14159265 / 180.0); return std::sqrt(dLat*dLat + dLon*dLon);
}

bool GPSPosition::isValid() const {
    return latitude_ >= -90.0 && latitude_ <= 90.0 && longitude_ >= -180.0 && longitude_ <= 180.0;
}

std::string GPSPosition::toString() const {
    char buf[64]; std::snprintf(buf, sizeof(buf), "%.6f,%.6f", latitude_, longitude_); return std::string(buf);
}

double GPSPosition::bearingTo(const GPSPosition& other) const {
    double dLon = (other.longitude_ - longitude_) * 3.14159265 / 180.0; double lat1 = latitude_ * 3.14159265 / 180.0; double lat2 = other.latitude_ * 3.14159265 / 180.0; double y = std::sin(dLon) * std::cos(lat2); double x = std::cos(lat1) * std::sin(lat2) - std::sin(lat1) * std::cos(lat2) * std::cos(dLon); double brng = std::atan2(y, x) * 180.0 / 3.14159265; return (brng + 360.0) - std::floor((brng + 360.0) / 360.0) * 360.0;
}

} // namespace ecommerce
