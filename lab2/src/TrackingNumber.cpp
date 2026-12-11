#include "postal/TrackingNumber.h"
#include "postal/exceptions.h"
#include "postal/postal.h"
#include <numeric>

namespace postal {

TrackingNumber TrackingNumber::generate(const std::string &cc) {
  static int counter = 1000;
  counter++;
  std::string code = cc + std::to_string(counter) + "INT";
  int checksum = std::accumulate(code.begin(), code.end(), 0);
  return TrackingNumber(code, "CC+NNN+INT", cc, checksum % 10);
}

bool TrackingNumber::validate() const {
  if (code_.size() < 8) {
    return false;
  }
  int sum = std::accumulate(code_.begin(), code_.end(), 0);
  return (sum % 10) == checksum_;
}

std::string TrackingNumber::parse() const { return code_; }

std::string TrackingNumber::format() const {
  return code_ + " (" + countryCode_ + ")";
}

} // namespace postal
