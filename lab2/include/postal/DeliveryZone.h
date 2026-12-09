#ifndef POSTAL_DELIVERYZONE_H
#define POSTAL_DELIVERYZONE_H

#include <string>
#include <vector>


namespace postal {

// Класс DeliveryZone
class DeliveryZone {
public:
    DeliveryZone() = default;
    explicit DeliveryZone(const std::string& code, const std::string& desc, long long rate, const std::vector<std::string>& areas) : zoneCode_(code), description_(desc), baseRateMinor_(rate), coveredAreas_(areas) {}
    virtual ~DeliveryZone() = default;
    long long calculateRate(const std::string& region) const;
    std::string describe() const;
    bool includesArea(const std::string& region) const;
    std::string format() const;
    const std::string& getZoneCode() const { return zoneCode_; }
    std::string& getZoneCode() { return zoneCode_; }
    void setZoneCode(const std::string& v) { zoneCode_ = v; }
    const std::string& getDescription() const { return description_; }
    std::string& getDescription() { return description_; }
    void setDescription(const std::string& v) { description_ = v; }
    const long long& getBaseRateMinor() const { return baseRateMinor_; }
    long long& getBaseRateMinor() { return baseRateMinor_; }
    void setBaseRateMinor(const long long& v) { baseRateMinor_ = v; }
    const std::vector<std::string>& getCoveredAreas() const { return coveredAreas_; }
    std::vector<std::string>& getCoveredAreas() { return coveredAreas_; }
    void setCoveredAreas(const std::vector<std::string>& v) { coveredAreas_ = v; }

protected:
    std::string zoneCode_; // код зоны
    std::string description_; // описание зоны
    long long baseRateMinor_ = 0; // базовый тариф зоны
    std::vector<std::string> coveredAreas_; // охватываемые регионы
};

} // namespace postal

#endif // POSTAL_DELIVERYZONE_H
