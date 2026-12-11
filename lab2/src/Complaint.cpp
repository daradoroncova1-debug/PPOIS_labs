#include "postal/Complaint.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Complaint::file() {
    if (filedBy_ == nullptr) throw PostalException("null sender"); complaintId_ = "CMP" + std::to_string(std::time(nullptr)); status_ = "filed";
}

void Complaint::resolve() {
    if (status_ == "resolved") throw PostalException("already resolved"); status_ = "resolved";
}

void Complaint::escalate() {
    if (status_ == "filed") status_ = "escalated"; else throw PostalException("cannot escalate");
}

void Complaint::assignTo(Postmaster* pm) {
    if (pm == nullptr) throw PostalException("null postmaster"); status_ = "assigned:" + pm->getEmployeeId();
}

std::string Complaint::describe() const {
    return complaintId_ + ": " + description_ + " [" + status_ + "]";
}

} // namespace postal
