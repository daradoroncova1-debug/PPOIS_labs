#include "postal/FragileMail.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

Money FragileMail::calculatePostage() {
    long long base = 3000; long long pkg = packagingLevel_ * 800; long long total = base + pkg; return Money(total, postage_.getAmount().getCurrencyCode(), 2);
}

void FragileMail::specialHandling(const std::string& instr) {
    handlingInstructions_ = instr; warningLabels_.push_back("FRAGILE");
}

bool FragileMail::validatePackaging() const {
    return packagingLevel_ >= 1 && !handlingInstructions_.empty();
}

std::string FragileMail::describe() const {
    return "Fragile[" + handlingInstructions_ + ",L" + std::to_string(packagingLevel_) + "] " + getDescription();
}

} // namespace postal
