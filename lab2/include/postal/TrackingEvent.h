#ifndef POSTAL_TRACKINGEVENT_H
#define POSTAL_TRACKINGEVENT_H

#include <string>

namespace postal {
    class DeliveryStatus;
} // namespace postal


namespace postal {

// Класс TrackingEvent
class TrackingEvent {
public:
    TrackingEvent() = default;
    explicit TrackingEvent(long long ts, const std::string& loc, DeliveryStatus* st, const std::string& desc, const std::string& op) : timestamp_(ts), location_(loc), status_(st), description_(desc), operatorName_(op) {}
    virtual ~TrackingEvent() = default;
    std::string format() const;
    bool isSignificant() const;
    void archive();
    std::string describe() const;
    const long long& getTimestamp() const { return timestamp_; }
    long long& getTimestamp() { return timestamp_; }
    void setTimestamp(const long long& v) { timestamp_ = v; }
    const std::string& getLocation() const { return location_; }
    std::string& getLocation() { return location_; }
    void setLocation(const std::string& v) { location_ = v; }
    DeliveryStatus* getStatus() const { return status_; }
    void setStatus(DeliveryStatus* v) { status_ = v; }
    const std::string& getDescription() const { return description_; }
    std::string& getDescription() { return description_; }
    void setDescription(const std::string& v) { description_ = v; }
    const std::string& getOperatorName() const { return operatorName_; }
    std::string& getOperatorName() { return operatorName_; }
    void setOperatorName(const std::string& v) { operatorName_ = v; }

protected:
    long long timestamp_ = 0; // когда
    std::string location_; // где
    DeliveryStatus* status_ = nullptr; // статус-владелец
    std::string description_; // описание
    std::string operatorName_; // оператор/сотрудник
};

} // namespace postal

#endif // POSTAL_TRACKINGEVENT_H
