#include "postal/PostalCode.h"
#include "postal/exceptions.h"
#include "postal/postal.h"
#include <algorithm>
#include <cctype>

namespace postal {

bool PostalCode::validate() const {
  if (code_.size() < 4 || code_.size() > 10)
    return false;
  return std::all_of(code_.begin(), code_.end(), [](char c) {
    return std::isdigit(static_cast<unsigned char>(c)) || c == '-' || c == ' ';
  });
}

std::string PostalCode::format() const {
  std::string r;
  for (char c : code_) {
    if (c != ' ' && c != '-')
      r += c;
  }
  return r;
}

bool PostalCode::matchesCountry(const std::string &cc) const {
  return countryCode_ == cc;
}

PostalCode PostalCode::parse(const std::string &raw, const std::string &cc) {
  std::string cleaned;
  for (char c : raw) {
    if (std::isdigit(static_cast<unsigned char>(c)))
      cleaned += c;
  }
  return PostalCode(cleaned, cc, "NNNNNN");
}

} // namespace postal
