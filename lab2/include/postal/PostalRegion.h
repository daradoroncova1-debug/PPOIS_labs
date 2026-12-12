#ifndef POSTAL_POSTALREGION_H
#define POSTAL_POSTALREGION_H

#include <string>
#include <vector>

#include "postal/PostOffice.h"

namespace postal {

// Класс PostalRegion
class PostalRegion {
public:
    PostalRegion() = default;
    explicit PostalRegion(const std::string& code, const std::string& name, const std::vector<PostOffice*>& offices, long long population) : regionCode_(code), name_(name), offices_(offices), population_(population) {}
    virtual ~PostalRegion() = default;
    void addOffice(PostOffice* office);
    PostOffice* getOffice(const std::string& code) const;
    std::string calculateStats() const;
    std::string describe() const;
    long long totalOffices() const;
    const std::string& getRegionCode() const { return regionCode_; }
    std::string& getRegionCode() { return regionCode_; }
    void setRegionCode(const std::string& v) { regionCode_ = v; }
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::vector<PostOffice*>& getOffices() const { return offices_; }
    std::vector<PostOffice*>& getOffices() { return offices_; }
    void setOffices(const std::vector<PostOffice*>& v) { offices_ = v; }
    const long long& getPopulation() const { return population_; }
    long long& getPopulation() { return population_; }
    void setPopulation(const long long& v) { population_ = v; }

protected:
    std::string regionCode_; // код региона
    std::string name_; // название
    std::vector<PostOffice*> offices_; // отделения
    long long population_ = 0; // население
};

} // namespace postal

#endif // POSTAL_POSTALREGION_H
