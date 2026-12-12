#ifndef POSTAL_RETURNRECORD_H
#define POSTAL_RETURNRECORD_H

#include <ctime>
#include <string>

namespace postal {
    class MailItem;
} // namespace postal

#include "postal/Address.h"

namespace postal {

// Класс ReturnRecord
class ReturnRecord {
public:
    ReturnRecord() = default;
    virtual ~ReturnRecord() = default;
    void process();
    void log();
    std::string describe() const;
    void approve();
    MailItem* getMailItem() const { return mailItem_; }
    void setMailItem(MailItem* v) { mailItem_ = v; }
    const std::string& getReason() const { return reason_; }
    std::string& getReason() { return reason_; }
    void setReason(const std::string& v) { reason_ = v; }
    const Address& getReturnAddress() const { return returnAddress_; }
    Address& getReturnAddress() { return returnAddress_; }
    void setReturnAddress(const Address& v) { returnAddress_ = v; }
    const long long& getProcessedAt() const { return processedAt_; }
    long long& getProcessedAt() { return processedAt_; }
    void setProcessedAt(const long long& v) { processedAt_ = v; }
    const std::string& getStatus() const { return status_; }
    std::string& getStatus() { return status_; }
    void setStatus(const std::string& v) { status_ = v; }

protected:
    MailItem* mailItem_ = nullptr; // отправление
    std::string reason_; // причина возврата
    Address returnAddress_; // адрес возврата
    long long processedAt_ = 0; // когда обработан
    std::string status_; // статус
};

} // namespace postal

#endif // POSTAL_RETURNRECORD_H
