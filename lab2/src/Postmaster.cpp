#include "postal/Postmaster.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Postmaster::authorizeInsured(InsuredMail* mail) {
    if (mail == nullptr) throw InvalidMailDataException("null"); if (authorizationLevel_ < 3) throw PostalException("not authorized"); mail->setClaimEligible(true); decisions_++;
}

void Postmaster::resolveComplaint(Complaint* c) {
    if (c == nullptr) throw InvalidMailDataException("null"); c->resolve(); decisions_++;
}

long long Postmaster::approveCompensation(const Insurance& ins, long long amount) {
    long long paid = const_cast<Insurance&>(ins).payOut(amount); decisions_++; return paid;
}

std::string Postmaster::reviewDailyReport() const {
    return "decisions=" + std::to_string(decisions_) + "; level=" + std::to_string(authorizationLevel_);
}

void Postmaster::assignPostman(MailItem* item, Postman* p) {
    if (item == nullptr || p == nullptr) throw PostalException("null"); std::vector<MailItem*> bag; bag.push_back(item); p->loadBag(bag);
}

void Postmaster::closeOffice() {
    if (managedOffice_) managedOffice_->close();
}

} // namespace postal
