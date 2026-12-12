#include "postal/Customer.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Customer::registerCustomer() {
    customerId_ = "C" + std::to_string(std::time(nullptr));
}

void Customer::updateProfile(Sender* s) {
    if (s == nullptr) throw PostalException("null sender"); senderProfile_ = s;
}

long long Customer::earnPoints(long long amount) {
    loyaltyPoints_ += amount / 100; return loyaltyPoints_;
}

long long Customer::redeemPoints(long long qty) {
    if (qty > loyaltyPoints_) throw PostalException("insufficient points"); loyaltyPoints_ -= qty; return qty;
}

std::string Customer::describe() const {
    return customerId_ + " pts=" + std::to_string(loyaltyPoints_);
}

} // namespace postal
