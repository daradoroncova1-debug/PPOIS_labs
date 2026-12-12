#ifndef POSTAL_ADDRESS_H
#define POSTAL_ADDRESS_H

#include <string>

namespace postal {
    class Address;
} // namespace postal

#include "postal/GPSPosition.h"
#include "postal/PostalCode.h"

namespace postal {

// Класс Address
class Address {
public:
    Address() = default;
    explicit Address(const std::string& country, const std::string& region, const std::string& city, const std::string& street, const std::string& house, const std::string& apt, const PostalCode& pc, const GPSPosition& coords) : country_(country), region_(region), city_(city), street_(street), houseNumber_(house), apartmentNumber_(apt), postalCode_(pc), coordinates_(coords) {}
    virtual ~Address() = default;
    std::string format() const;
    bool validate() const;
    bool isInternational(const Address& other) const;
    std::string toString() const;
    bool updateField(const std::string& field, const std::string& value);
    const std::string& getCountry() const { return country_; }
    std::string& getCountry() { return country_; }
    void setCountry(const std::string& v) { country_ = v; }
    const std::string& getRegion() const { return region_; }
    std::string& getRegion() { return region_; }
    void setRegion(const std::string& v) { region_ = v; }
    const std::string& getCity() const { return city_; }
    std::string& getCity() { return city_; }
    void setCity(const std::string& v) { city_ = v; }
    const std::string& getStreet() const { return street_; }
    std::string& getStreet() { return street_; }
    void setStreet(const std::string& v) { street_ = v; }
    const std::string& getHouseNumber() const { return houseNumber_; }
    std::string& getHouseNumber() { return houseNumber_; }
    void setHouseNumber(const std::string& v) { houseNumber_ = v; }
    const std::string& getApartmentNumber() const { return apartmentNumber_; }
    std::string& getApartmentNumber() { return apartmentNumber_; }
    void setApartmentNumber(const std::string& v) { apartmentNumber_ = v; }
    const PostalCode& getPostalCode() const { return postalCode_; }
    PostalCode& getPostalCode() { return postalCode_; }
    void setPostalCode(const PostalCode& v) { postalCode_ = v; }
    const GPSPosition& getCoordinates() const { return coordinates_; }
    GPSPosition& getCoordinates() { return coordinates_; }
    void setCoordinates(const GPSPosition& v) { coordinates_ = v; }

protected:
    std::string country_; // страна
    std::string region_; // область/штат
    std::string city_; // город
    std::string street_; // улица
    std::string houseNumber_; // номер дома
    std::string apartmentNumber_; // номер квартиры/офиса
    PostalCode postalCode_; // почтовый индекс
    GPSPosition coordinates_; // географические координаты
};

} // namespace postal

#endif // POSTAL_ADDRESS_H
