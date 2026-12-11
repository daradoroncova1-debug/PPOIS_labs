#ifndef POSTAL_POSTALSERVICE_H
#define POSTAL_POSTALSERVICE_H

#include <string>
#include <vector>

namespace postal {
    class Complaint;
    class InsuredMail;
    class MailItem;
    class NotificationService;
    class PostOffice;
    class PostalRegion;
    class Postman;
    class Postmaster;
    class Sender;
    class TrackingSystem;
} // namespace postal

#include "postal/Address.h"
#include "postal/TrackingNumber.h"

namespace postal {

// Класс PostalService
class PostalService {
public:
    PostalService() = default;
    explicit PostalService(const std::string& name, const Address& hq, int year) : name_(name), headquarters_(hq), establishedYear_(year) {}
    virtual ~PostalService() = default;
    TrackingNumber sendMail(MailItem* item, Sender* sender, PostOffice* office);
    std::string track(const TrackingNumber& tn) const;
    bool deliver(MailItem* item, Postman* postman);
    void registerOffice(PostOffice* office, const std::string& regionCode);
    void handleComplaint(Complaint* c, Postmaster* pm);
    long long compensate(InsuredMail* mail, Postmaster* pm);
    std::string generateReport() const;
    void registerRegion(PostalRegion* region);
    const std::string& getName() const { return name_; }
    std::string& getName() { return name_; }
    void setName(const std::string& v) { name_ = v; }
    const std::vector<PostalRegion*>& getRegions() const { return regions_; }
    std::vector<PostalRegion*>& getRegions() { return regions_; }
    void setRegions(const std::vector<PostalRegion*>& v) { regions_ = v; }
    TrackingSystem* getTracking() const { return tracking_; }
    void setTracking(TrackingSystem* v) { tracking_ = v; }
    NotificationService* getNotifications() const { return notifications_; }
    void setNotifications(NotificationService* v) { notifications_ = v; }
    const Address& getHeadquarters() const { return headquarters_; }
    Address& getHeadquarters() { return headquarters_; }
    void setHeadquarters(const Address& v) { headquarters_ = v; }
    const int& getEstablishedYear() const { return establishedYear_; }
    int& getEstablishedYear() { return establishedYear_; }
    void setEstablishedYear(const int& v) { establishedYear_ = v; }

protected:
    std::string name_; // название службы
    std::vector<PostalRegion*> regions_; // регионы
    TrackingSystem* tracking_ = nullptr; // система трекинга
    NotificationService* notifications_ = nullptr; // уведомления
    Address headquarters_; // главный офис
    int establishedYear_ = 0; // год основания
};

} // namespace postal

#endif // POSTAL_POSTALSERVICE_H
