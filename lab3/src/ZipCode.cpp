#include "ecommerce/ZipCode.h"
#include "ecommerce/ecommerce.h"
#include "ecommerce/exceptions.h"
#include <algorithm>
#include <cctype>

namespace ecommerce {

bool ZipCode::validate() const {
  if (code_.size() < 4 || code_.size() > 10)
    return false;
  return std::all_of(code_.begin(), code_.end(), [](char c) {
    return std::isdigit(static_cast<unsigned char>(c)) || c == '-' || c == ' ';
  });
}

std::string ZipCode::format() const {
  std::string r;
  for (char c : code_) {
    if (c != ' ' && c != '-')
      r += c;
  }
  return r;
}

bool ZipCode::matchesCountry(const std::string &cc) const {
  return countryCode_ == cc;
}

ZipCode ZipCode::parse(const std::string &raw, const std::string &cc) {
  std::string cleaned;
  for (char c : raw) {
    if (std::isdigit(static_cast<unsigned char>(c)))
      cleaned += c;
  }
  return ZipCode(cleaned, cc, "NNNNNN");
}

} // namespace ecommerce
