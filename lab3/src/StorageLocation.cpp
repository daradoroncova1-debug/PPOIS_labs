#include "ecommerce/StorageLocation.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void StorageLocation::assign(Product* p) {
    if (p == nullptr) throw ProductNotFoundException("null product"); if (occupied_) throw ECommerceException("location occupied"); occupied_ = true;
}

void StorageLocation::release() {
    occupied_ = false;
}

std::string StorageLocation::describe() const {
    return code_ + " (" + aisle_ + "-" + shelf_ + "-" + bin_ + ")";
}

} // namespace ecommerce
