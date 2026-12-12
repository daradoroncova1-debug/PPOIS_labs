#include "ecommerce/exceptions.h"

// All exception classes are header-only (inline constructors).
// This translation unit exists so the build system has a .cpp for the module.
namespace ecommerce {
namespace exceptions_detail {
static inline void suppress_unused_warning() {}
} // namespace exceptions_detail
} // namespace ecommerce
