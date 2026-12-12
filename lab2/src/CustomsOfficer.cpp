#include "postal/CustomsOfficer.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

bool CustomsOfficer::inspect(InternationalMail* mail) {
    if (mail == nullptr) throw InvalidMailDataException("null"); return mail->validateCustoms();
}

void CustomsOfficer::clearCustoms(CustomsDeclaration* decl) {
    if (decl == nullptr) throw InvalidMailDataException("null"); if (!decl->validate()) throw CustomsHeldException("invalid declaration"); clearanceCount_++;
}

void CustomsOfficer::rejectItem(InternationalMail* mail, const std::string& reason) {
    if (mail == nullptr) throw InvalidMailDataException("null"); mail->updateStatus("customs-rejected:" + reason); rejectedCount_++;
}

long long CustomsOfficer::applyTariff(CustomsDeclaration* decl, double rate) {
    if (decl == nullptr) throw InvalidMailDataException("null"); return decl->applyTariff(rate);
}

std::string CustomsOfficer::logInspection() const {
    return "cleared=" + std::to_string(clearanceCount_) + "; rejected=" + std::to_string(rejectedCount_);
}

} // namespace postal
