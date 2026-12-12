#include "postal/Sorter.h"
#include "postal/exceptions.h"
#include "postal/postal.h"

namespace postal {

void Sorter::sortMail(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->updateStatus("sorted"); processedCount_++;
}

void Sorter::scanItem(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); /* scan barcode */ (void)item;
}

void Sorter::assignBin(MailItem* item) {
    if (item == nullptr) throw InvalidMailDataException("null"); item->updateStatus("binned");
}

long long Sorter::reportDailyCount() const {
    return processedCount_;
}

void Sorter::startShift() {
    processedCount_ = 0;
}

} // namespace postal
