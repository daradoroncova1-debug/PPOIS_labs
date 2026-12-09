#ifndef POSTAL_COMPLAINT_H
#define POSTAL_COMPLAINT_H

#include <ctime>
#include <string>

namespace postal {
    class MailItem;
    class Postmaster;
    class Sender;
} // namespace postal


namespace postal {

// Класс Complaint
class Complaint {
public:
    Complaint() = default;
    virtual ~Complaint() = default;
    void file();
    void resolve();
    void escalate();
    void assignTo(Postmaster* pm);
    std::string describe() const;
    const std::string& getComplaintId() const { return complaintId_; }
    std::string& getComplaintId() { return complaintId_; }
    void setComplaintId(const std::string& v) { complaintId_ = v; }
    Sender* getFiledBy() const { return filedBy_; }
    void setFiledBy(Sender* v) { filedBy_ = v; }
    MailItem* getAbout() const { return about_; }
    void setAbout(MailItem* v) { about_ = v; }
    const std::string& getDescription() const { return description_; }
    std::string& getDescription() { return description_; }
    void setDescription(const std::string& v) { description_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }

protected:
    std::string complaintId_; // ид жалобы
    Sender* filedBy_ = nullptr; // кто подал
    MailItem* about_ = nullptr; // по поводу
    std::string description_; // описание
    std::string status_; // статус
};

} // namespace postal

#endif // POSTAL_COMPLAINT_H
