cmake_minimum_required(VERSION 3.16)
project(vehicle_maintenance_tracking_system LANGUAGES C CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

include(cmake/Dependencies.cmake)

add_library(vmt_core STATIC
    src/models/date.cpp
    src/models/money.cpp
    src/models/owner.cpp
    src/models/mechanic.cpp
    src/models/vehicle.cpp
    src/models/work_type.cpp
    src/models/consumable.cpp
    src/models/order_item.cpp
    src/models/work_order.cpp
    src/models/planned_maintenance.cpp
)
target_include_directories(vmt_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(vmt_database STATIC
    src/database/database.cpp
    src/database/statement.cpp
    src/database/owner_repository.cpp
    src/database/vehicle_repository.cpp
    src/database/catalog_repository.cpp
    src/database/mechanic_repository.cpp
    src/database/order_repository.cpp
    src/database/maintenance_repository.cpp
)
target_link_libraries(vmt_database PUBLIC vmt_core ${VMT_SQLITE_TARGET})

add_library(vmt_services STATIC
    src/services/app_service.cpp
    src/services/seed_service.cpp
)
target_link_libraries(vmt_services PUBLIC vmt_database)

add_executable(vmt_app
    src/main.cpp
    src/ui/main_window.cpp
)
target_link_libraries(vmt_app PRIVATE vmt_services Qt6::Widgets)
if(TARGET qt_runtime)
    add_dependencies(vmt_app qt_runtime)
endif()

include(CTest)

if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    function(add_vmt_test name)
        add_executable(${name} tests/${name}.cpp)
        target_link_libraries(${name} PRIVATE vmt_core GTest::gtest_main)
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    function(add_vmt_database_test name)
        add_executable(${name} tests/${name}.cpp)
        target_link_libraries(${name} PRIVATE vmt_database GTest::gtest_main)
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    function(add_vmt_services_test name)
        add_executable(${name} tests/${name}.cpp)
        target_link_libraries(${name} PRIVATE vmt_services GTest::gtest_main)
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    add_vmt_test(date_test)
    add_vmt_test(money_test)
    add_vmt_test(owner_test)
    add_vmt_test(vehicle_test)
    add_vmt_test(order_item_test)
    add_vmt_test(planned_maintenance_test)
    add_vmt_database_test(repository_test)
    add_vmt_services_test(seed_service_test)
endif()
