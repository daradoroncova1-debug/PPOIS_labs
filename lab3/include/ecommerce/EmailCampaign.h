#ifndef ECOMMERCE_EMAILCAMPAIGN_H
#define ECOMMERCE_EMAILCAMPAIGN_H

#include <ctime>
#include <string>
#include <vector>


namespace ecommerce {

// Класс EmailCampaign
class EmailCampaign {
public:
    EmailCampaign() = default;
    virtual ~EmailCampaign() = default;
    void send();
    void schedule(long long timestamp);
    void trackOpen();
    std::string describe() const;
    const std::string& getSubject() const { return subject_; }
    std::string& getSubject() { return subject_; }
    void setSubject(const std::string& v) { subject_ = v; }
    const std::string& getBody() const { return body_; }
    std::string& getBody() { return body_; }
    void setBody(const std::string& v) { body_ = v; }
    const std::vector<std::string>& getRecipients() const { return recipients_; }
    std::vector<std::string>& getRecipients() { return recipients_; }
    void setRecipients(const std::vector<std::string>& v) { recipients_ = v; }
    const long long& getSentAt() const { return sentAt_; }
    long long& getSentAt() { return sentAt_; }
    void setSentAt(const long long& v) { sentAt_ = v; }
    const double& getOpenRate() const { return openRate_; }
    double& getOpenRate() { return openRate_; }
    void setOpenRate(const double& v) { openRate_ = v; }
    const std::string& getCampaignId() const { return campaignId_; }
    std::string& getCampaignId() { return campaignId_; }
    void setCampaignId(const std::string& v) { campaignId_ = v; }

protected:
    std::string subject_; // тема
    std::string body_; // текст
    std::vector<std::string> recipients_; // получатели
    long long sentAt_ = 0; // когда отправлено
    double openRate_ = 0.0; // доля открытий
    std::string campaignId_; // ид кампании
};

} // namespace ecommerce

#endif // ECOMMERCE_EMAILCAMPAIGN_H
