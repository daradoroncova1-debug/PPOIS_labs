#include "postal/MailCarrier.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void MailCarrier::load(const std::vector<MailItem *> &items) {
  if (!assignedVehicle_)
    throw PostalException("no vehicle");
  for (auto it : items)
    assignedVehicle_->load(it);
}

void MailCarrier::driveRoute(Route *route) {
  if (route == nullptr)
    throw PostalException("null route");
  currentRoute_ = route;
  route->calculateDistance();
  hoursWorked_ += route->getEstimatedTime() / 3600;
}

void MailCarrier::unload() {
  if (!assignedVehicle_)
    return; /* unload all */
}

void MailCarrier::reportDelay(const std::string &reason) {
  if (currentRoute_) {
    Address dummyAddress;
    currentRoute_->addStop(dummyAddress);
  }
  (void)reason; /* placeholder */
}

void MailCarrier::rest() { hoursWorked_ = 0; }

} // namespace postal
