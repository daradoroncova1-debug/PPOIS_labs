#ifndef ECOMMERCE_STORAGELOCATION_H
#define ECOMMERCE_STORAGELOCATION_H

#include <string>

namespace ecommerce {
    class Product;
} // namespace ecommerce


namespace ecommerce {

// Класс StorageLocation
class StorageLocation {
public:
    StorageLocation() = default;
    virtual ~StorageLocation() = default;
    void assign(Product* p);
    void release();
    std::string describe() const;
    const std::string& getCode() const { return code_; }
    std::string& getCode() { return code_; }
    void setCode(const std::string& v) { code_ = v; }
    const std::string& getAisle() const { return aisle_; }
    std::string& getAisle() { return aisle_; }
    void setAisle(const std::string& v) { aisle_ = v; }
    const std::string& getShelf() const { return shelf_; }
    std::string& getShelf() { return shelf_; }
    void setShelf(const std::string& v) { shelf_ = v; }
    const std::string& getBin() const { return bin_; }
    std::string& getBin() { return bin_; }
    void setBin(const std::string& v) { bin_ = v; }
    const bool& getOccupied() const { return occupied_; }
    bool& getOccupied() { return occupied_; }
    void setOccupied(const bool& v) { occupied_ = v; }

protected:
    std::string code_; // код места
    std::string aisle_; // проход
    std::string shelf_; // полка
    std::string bin_; // ячейка
    bool occupied_ = false; // занято
};

} // namespace ecommerce

#endif // ECOMMERCE_STORAGELOCATION_H
