#ifndef POSTAL_PARCEL_H
#define POSTAL_PARCEL_H

#include <string>

namespace postal {
    class StorageUnit;
} // namespace postal

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс Parcel (наследник MailItem)
class Parcel : public MailItem {
public:
    Parcel() = default;
    virtual ~Parcel() = default;
    double calculateVolume() const;
    Money calculatePostage() override;
    void pack(StorageUnit& unit);
    void unpack();
    std::string describe() const;
    const double& getLengthCm() const { return lengthCm_; }
    double& getLengthCm() { return lengthCm_; }
    void setLengthCm(const double& v) { lengthCm_ = v; }
    const double& getWidthCm() const { return widthCm_; }
    double& getWidthCm() { return widthCm_; }
    void setWidthCm(const double& v) { widthCm_ = v; }
    const double& getHeightCm() const { return heightCm_; }
    double& getHeightCm() { return heightCm_; }
    void setHeightCm(const double& v) { heightCm_ = v; }
    const std::string& getContentsDescription() const { return contentsDescription_; }
    std::string& getContentsDescription() { return contentsDescription_; }
    void setContentsDescription(const std::string& v) { contentsDescription_ = v; }
    const bool& getFragile() const { return fragile_; }
    bool& getFragile() { return fragile_; }
    void setFragile(const bool& v) { fragile_ = v; }

protected:
    double lengthCm_ = 0.0; // длина
    double widthCm_ = 0.0; // ширина
    double heightCm_ = 0.0; // высота
    std::string contentsDescription_; // описание содержимого
    bool fragile_ = false; // хрупкое
};

} // namespace postal

#endif // POSTAL_PARCEL_H
