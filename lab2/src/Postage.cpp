#include "postal/Postage.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money Postage::calculate() {
    long long base = category_.calculateRate(0); long long weightRate = category_.calculateRate(weight_.getGrams()); long long zoneRate = zone_.calculateRate("default"); long long total = base + weightRate + zoneRate; return Money(total, amount_.getCurrencyCode(), 2);
}

Money Postage::applyDiscount(int percent) {
    long long total = calculate().getAmountMinor(); long long discounted = total - (total * percent / 100); return Money(discounted, amount_.getCurrencyCode(), 2);
}

std::string Postage::format() const {
    return amount_.format() + (paid_ ? " [paid]" : " [due]");
}

std::string Postage::breakdown() const {
    return "category=" + category_.describe() + "; zone=" + zone_.describe() + "; weight=" + std::to_string(weight_.getGrams()) + "g";
}

bool Postage::isPaid() const {
    return paid_;
}

} // namespace postal
