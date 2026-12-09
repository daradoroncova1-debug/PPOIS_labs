#ifndef POSTAL_PERISHABLEMAIL_H
#define POSTAL_PERISHABLEMAIL_H

#include <ctime>
#include <string>

#include "postal/MailItem.h"
#include "postal/Money.h"

namespace postal {

// Класс PerishableMail (наследник MailItem)
class PerishableMail : public MailItem {
public:
    PerishableMail() = default;
    virtual ~PerishableMail() = default;
    Money calculatePostage() override;
    bool checkExpiry() const;
    bool requiresColdChainTransport() const;
    bool validateStorage() const;
    std::string describe() const;
    const long long& getExpiryTimestamp() const { return expiryTimestamp_; }
    long long& getExpiryTimestamp() { return expiryTimestamp_; }
    void setExpiryTimestamp(const long long& v) { expiryTimestamp_ = v; }
    const double& getStorageTemperature() const { return storageTemperature_; }
    double& getStorageTemperature() { return storageTemperature_; }
    void setStorageTemperature(const double& v) { storageTemperature_ = v; }
    const bool& getRequiresColdChain() const { return requiresColdChain_; }
    bool& getRequiresColdChain() { return requiresColdChain_; }
    void setRequiresColdChain(const bool& v) { requiresColdChain_ = v; }
    const std::string& getBatchNumber() const { return batchNumber_; }
    std::string& getBatchNumber() { return batchNumber_; }
    void setBatchNumber(const std::string& v) { batchNumber_ = v; }

protected:
    long long expiryTimestamp_ = 0; // срок годности
    double storageTemperature_ = 0.0; // температура хранения
    bool requiresColdChain_ = false; // нужна холодовая цепь
    std::string batchNumber_; // номер партии
};

} // namespace postal

#endif // POSTAL_PERISHABLEMAIL_H
