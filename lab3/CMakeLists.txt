cmake_minimum_required(VERSION 3.10)
project(ecommerce_store CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTING "Build unit tests" ON)
option(CODE_COVERAGE "Enable code coverage instrumentation" OFF)

if(CODE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---------- Static library of the object model ----------
add_library(ecommerce_lib STATIC
    src/Money.cpp
    src/ZipCode.cpp
    src/GPSPosition.cpp
    src/Address.cpp
    src/Quantity.cpp
    src/Product.cpp
    src/PhysicalProduct.cpp
    src/DigitalProduct.cpp
    src/SubscriptionProduct.cpp
    src/BundledProduct.cpp
    src/GiftCard.cpp
    src/PerishableProduct.cpp
    src/FragileProduct.cpp
    src/LargeItem.cpp
    src/CustomMadeProduct.cpp
    src/RefurbishedProduct.cpp
    src/Catalog.cpp
    src/User.cpp
    src/Customer.cpp
    src/Seller.cpp
    src/Admin.cpp
    src/Manager.cpp
    src/WarehouseStaff.cpp
    src/DeliveryAgent.cpp
    src/CustomerServiceAgent.cpp
    src/CartItem.cpp
    src/Cart.cpp
    src/OrderItem.cpp
    src/Order.cpp
    src/Invoice.cpp
    src/Receipt.cpp
    src/ReturnRequest.cpp
    src/Payment.cpp
    src/PaymentMethod.cpp
    src/CreditCard.cpp
    src/PayPal.cpp
    src/CryptoPayment.cpp
    src/Wallet.cpp
    src/Shipment.cpp
    src/ShippingMethod.cpp
    src/StandardShipping.cpp
    src/ExpressShipping.cpp
    src/Pickup.cpp
    src/TrackingInfo.cpp
    src/Discount.cpp
    src/PercentageDiscount.cpp
    src/FixedDiscount.cpp
    src/Coupon.cpp
    src/PromoCode.cpp
    src/StorageLocation.cpp
    src/StockItem.cpp
    src/Inventory.cpp
    src/Warehouse.cpp
    src/Supplier.cpp
    src/Wishlist.cpp
    src/LoyaltyProgram.cpp
    src/RewardPoint.cpp
    src/NotificationService.cpp
    src/EmailCampaign.cpp
    src/Transaction.cpp
    src/Tax.cpp
    src/Currency.cpp
    src/Ticket.cpp
    src/Feedback.cpp
    src/FAQ.cpp
    src/Category.cpp
    src/ProductReview.cpp
    src/Rating.cpp
    src/ECommerceStore.cpp
    src/exceptions.cpp
)
target_include_directories(ecommerce_lib PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ecommerce_lib PRIVATE
        -Wall -Wextra
        -Wno-unused-parameter -Wno-misleading-indentation -Wno-unused-variable)
endif()

# ---------- Demo executable ----------
add_executable(ecommerce_demo main.cpp)
target_link_libraries(ecommerce_demo PRIVATE ecommerce_lib)

# ---------- Unit tests ----------
if(BUILD_TESTING)
    find_package(Catch2 3 QUIET)
    if(Catch2_FOUND)
        set(CATCH2_TARGET  Catch2::Catch2WithMain)
        set(CATCH2_INCLUDE "")
    else()
        find_path(CATCH2_INCLUDE catch2/catch_amalgamated.hpp
                  PATHS ${CATCH2_ROOT} ENV CATCH2_ROOT)
        if(NOT CATCH2_INCLUDE)
            message(FATAL_ERROR
              "Catch2 not found. Either `apt install catch2`, or pass "
              "-DCATCH2_ROOT=<dir containing catch2/catch_amalgamated.{hpp,cpp}>")
        endif()
        add_library(catch2_amalgamated STATIC
            ${CATCH2_INCLUDE}/catch2/catch_amalgamated.cpp)
        target_include_directories(catch2_amalgamated PUBLIC ${CATCH2_INCLUDE})
        set(CATCH2_TARGET  catch2_amalgamated)
    endif()

    file(GLOB POSTAL_TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
    add_executable(ecommerce_tests ${POSTAL_TEST_SOURCES})
    target_link_libraries(ecommerce_tests PRIVATE ecommerce_lib ${CATCH2_TARGET})
    target_include_directories(ecommerce_tests PRIVATE include)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(ecommerce_tests PRIVATE
            -Wall -Wextra -Wno-unused-parameter -Wno-misleading-indentation)
    endif()
    if(CODE_COVERAGE)
        target_compile_options(ecommerce_tests PRIVATE --coverage -O0 -g)
    endif()
    enable_testing()
    add_test(NAME ecommerce_tests COMMAND ecommerce_tests)
endif()
