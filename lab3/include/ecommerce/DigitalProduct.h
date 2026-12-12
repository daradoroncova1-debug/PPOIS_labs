#ifndef ECOMMERCE_DIGITALPRODUCT_H
#define ECOMMERCE_DIGITALPRODUCT_H

#include <string>

#include "ecommerce/Money.h"
#include "ecommerce/Product.h"

namespace ecommerce {

// Класс DigitalProduct (наследник Product)
class DigitalProduct : public Product {
public:
    DigitalProduct() = default;
    virtual ~DigitalProduct() = default;
    Money calculateFinalPrice() override;
    std::string generateDownloadLink(const std::string& customerId);
    void revokeLicense(const std::string& customerId);
    std::string describe() const override;
    bool validate() const override;
    const std::string& getDownloadUrl() const { return downloadUrl_; }
    std::string& getDownloadUrl() { return downloadUrl_; }
    void setDownloadUrl(const std::string& v) { downloadUrl_ = v; }
    const double& getFileSizeMB() const { return fileSizeMB_; }
    double& getFileSizeMB() { return fileSizeMB_; }
    void setFileSizeMB(const double& v) { fileSizeMB_ = v; }
    const std::string& getLicense() const { return license_; }
    std::string& getLicense() { return license_; }
    void setLicense(const std::string& v) { license_ = v; }
    const std::string& getFormat() const { return format_; }
    std::string& getFormat() { return format_; }
    void setFormat(const std::string& v) { format_ = v; }

protected:
    std::string downloadUrl_; // URL скачивания
    double fileSizeMB_ = 0.0; // размер файла МБ
    std::string license_; // тип лицензии
    std::string format_; // формат файла
};

} // namespace ecommerce

#endif // ECOMMERCE_DIGITALPRODUCT_H
