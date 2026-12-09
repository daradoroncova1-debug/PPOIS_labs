#ifndef POSTAL_FORWARDINGRECORD_H
#define POSTAL_FORWARDINGRECORD_H

#include <ctime>
#include <string>

namespace postal {
    class MailItem;
    class PostOffice;
} // namespace postal


namespace postal {

// Класс ForwardingRecord
class ForwardingRecord {
public:
    ForwardingRecord() = default;
    virtual ~ForwardingRecord() = default;
    void log();
    void chain(PostOffice* next);
    std::string describe() const;
    bool validate() const;
    MailItem* getMailItem() const { return mailItem_; }
    void setMailItem(MailItem* v) { mailItem_ = v; }
    PostOffice* getFromOffice() const { return fromOffice_; }
    void setFromOffice(PostOffice* v) { fromOffice_ = v; }
    PostOffice* getToOffice() const { return toOffice_; }
    void setToOffice(PostOffice* v) { toOffice_ = v; }
    const long long& getForwardedAt() const { return forwardedAt_; }
    long long& getForwardedAt() { return forwardedAt_; }
    void setForwardedAt(const long long& v) { forwardedAt_ = v; }
    const long long& getTransitTime() const { return transitTime_; }
    long long& getTransitTime() { return transitTime_; }
    void setTransitTime(const long long& v) { transitTime_ = v; }

protected:
    MailItem* mailItem_ = nullptr; // отправление
    PostOffice* fromOffice_ = nullptr; // откуда
    PostOffice* toOffice_ = nullptr; // куда
    long long forwardedAt_ = 0; // когда
    long long transitTime_ = 0; // время в пути
};

} // namespace postal

#endif // POSTAL_FORWARDINGRECORD_H
