cmake_minimum_required(VERSION 3.16)
project(vehicle_maintenance_tracking_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)
find_package(SQLite3 REQUIRED)
find_package(GTest REQUIRED)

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
target_link_libraries(vmt_database PUBLIC vmt_core SQLite::SQLite3)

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

enable_testing()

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
