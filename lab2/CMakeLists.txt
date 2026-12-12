cmake_minimum_required(VERSION 3.10)
project(postal_service CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTING "Build unit tests" ON)
option(CODE_COVERAGE "Enable code coverage instrumentation" OFF)

if(CODE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---------- Static library of the object model ----------
add_library(postal_lib STATIC
    src/Money.cpp
    src/Weight.cpp
    src/PostalCode.cpp
    src/GPSPosition.cpp
    src/Address.cpp
    src/DeliveryStatus.cpp
    src/TrackingEvent.cpp
    src/TrackingNumber.cpp
    src/MailCategory.cpp
    src/DeliveryZone.cpp
    src/PostalTariff.cpp
    src/Postage.cpp
    src/Stamp.cpp
    src/Insurance.cpp
    src/CustomsDeclaration.cpp
    src/CashOnDelivery.cpp
    src/Payment.cpp
    src/MailItem.cpp
    src/Letter.cpp
    src/Postcard.cpp
    src/Parcel.cpp
    src/Package.cpp
    src/RegisteredMail.cpp
    src/InsuredMail.cpp
    src/InternationalMail.cpp
    src/FragileMail.cpp
    src/PerishableMail.cpp
    src/ExpressMail.cpp
    src/CashOnDeliveryMail.cpp
    src/Person.cpp
    src/Sender.cpp
    src/Recipient.cpp
    src/Postman.cpp
    src/Sorter.cpp
    src/Postmaster.cpp
    src/CustomsOfficer.cpp
    src/MailCarrier.cpp
    src/Mailbox.cpp
    src/Route.cpp
    src/StorageUnit.cpp
    src/StorageZone.cpp
    src/PostOffice.cpp
    src/SortingCenter.cpp
    src/DeliveryVehicle.cpp
    src/PostalRegion.cpp
    src/TrackingSystem.cpp
    src/NotificationService.cpp
    src/DeliveryRecord.cpp
    src/ForwardingRecord.cpp
    src/ReturnRecord.cpp
    src/PostalReceipt.cpp
    src/StampImpression.cpp
    src/Customer.cpp
    src/Complaint.cpp
    src/Invoice.cpp
    src/PostalService.cpp
    src/exceptions.cpp
)
target_include_directories(postal_lib PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(postal_lib PRIVATE
        -Wall -Wextra
        -Wno-unused-parameter -Wno-misleading-indentation -Wno-unused-variable)
endif()

# ---------- Demo executable ----------
add_executable(postal_demo main.cpp)
target_link_libraries(postal_demo PRIVATE postal_lib)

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
    add_executable(postal_tests ${POSTAL_TEST_SOURCES})
    target_link_libraries(postal_tests PRIVATE postal_lib ${CATCH2_TARGET})
    target_include_directories(postal_tests PRIVATE include)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(postal_tests PRIVATE
            -Wall -Wextra -Wno-unused-parameter -Wno-misleading-indentation)
    endif()
    if(CODE_COVERAGE)
        target_compile_options(postal_tests PRIVATE --coverage -O0 -g)
    endif()
    enable_testing()
    add_test(NAME postal_tests COMMAND postal_tests)
endif()
