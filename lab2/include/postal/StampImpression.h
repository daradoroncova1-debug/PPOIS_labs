#ifndef POSTAL_STAMPIMPRESSION_H
#define POSTAL_STAMPIMPRESSION_H

#include <ctime>
#include <string>

namespace postal {
    class PostOffice;
    class Stamp;
} // namespace postal


namespace postal {

// Класс StampImpression
class StampImpression {
public:
    StampImpression() = default;
    virtual ~StampImpression() = default;
    void imprint();
    bool verify() const;
    void cancel();
    std::string describe() const;
    Stamp* getStamp() const { return stamp_; }
    void setStamp(Stamp* v) { stamp_ = v; }
    const long long& getDate() const { return date_; }
    long long& getDate() { return date_; }
    void setDate(const long long& v) { date_ = v; }
    PostOffice* getOffice() const { return office_; }
    void setOffice(PostOffice* v) { office_ = v; }
    const std::string& getImpressionId() const { return impressionId_; }
    std::string& getImpressionId() { return impressionId_; }
    void setImpressionId(const std::string& v) { impressionId_ = v; }
    const bool& getCancelled() const { return cancelled_; }
    bool& getCancelled() { return cancelled_; }
    void setCancelled(const bool& v) { cancelled_ = v; }

protected:
    Stamp* stamp_ = nullptr; // марка
    long long date_ = 0; // дата
    PostOffice* office_ = nullptr; // отделение
    std::string impressionId_; // ид оттиска
    bool cancelled_ = false; // погашена
};

} // namespace postal

#endif // POSTAL_STAMPIMPRESSION_H
