#include "postal/PostalService.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

TrackingNumber PostalService::sendMail(MailItem* item, Sender* sender, PostOffice* office) {
    if (item == nullptr || sender == nullptr || office == nullptr) throw InvalidMailDataException("null argument"); if (!office->getIsOpen()) throw PostOfficeClosedException("office closed"); office->acceptMail(item); sender->sendMail(item); TrackingNumber tn = TrackingNumber::generate(item->getRecipientAddress().getCountry()); item->assignTrackingNumber(tn); return tn;
}

std::string PostalService::track(const TrackingNumber& tn) const {
    if (!tn.validate()) throw InvalidTrackingNumberException(tn.format()); if (!tracking_) return "no tracking"; return tracking_->getCurrentStatus(tn.parse());
}

bool PostalService::deliver(MailItem* item, Postman* postman) {
    if (item == nullptr || postman == nullptr) throw PostalException("null"); return postman->deliver(item);
}

void PostalService::registerOffice(PostOffice* office, const std::string& regionCode) {
    if (office == nullptr) throw PostalException("null office"); for (auto r : regions_) if (r->getRegionCode() == regionCode) { r->addOffice(office); return; } throw PostalException("unknown region");
}

void PostalService::handleComplaint(Complaint* c, Postmaster* pm) {
    if (c == nullptr || pm == nullptr) throw PostalException("null"); c->assignTo(pm); pm->resolveComplaint(c);
}

long long PostalService::compensate(InsuredMail* mail, Postmaster* pm) {
    if (mail == nullptr || pm == nullptr) throw PostalException("null"); return pm->approveCompensation(mail->getInsurance(), mail->getDeclaredValueMinor());
}

std::string PostalService::generateReport() const {
    std::string r = name_ + " (est. " + std::to_string(establishedYear_) + ")\n"; for (auto reg : regions_) r += reg->calculateStats() + "\n"; if (tracking_) r += tracking_->generateReport() + "\n"; if (notifications_) r += notifications_->logActivity() + "\n"; return r;
}

void PostalService::registerRegion(PostalRegion* region) {
    if (region == nullptr) throw PostalException("null region"); regions_.push_back(region);
}

} // namespace postal
