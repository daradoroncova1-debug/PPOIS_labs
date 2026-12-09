#include "postal/TrackingNumber.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

TrackingNumber TrackingNumber::generate(const std::string& cc) {
    static int counter = 1000; counter++; std::string code = cc + std::to_string(counter) + "INT"; int checksum = 0; for (char c : code) checksum += static_cast<int>(c); return TrackingNumber(code, "CC+NNN+INT", cc, checksum % 10);
}

bool TrackingNumber::validate() const {
    if (code_.size() < 8) return false; int sum = 0; for (char c : code_) sum += static_cast<int>(c); return (sum % 10) == checksum_;
}

std::string TrackingNumber::parse() const {
    return code_;
}

std::string TrackingNumber::format() const {
    return code_ + " (" + countryCode_ + ")";
}

} // namespace postal
