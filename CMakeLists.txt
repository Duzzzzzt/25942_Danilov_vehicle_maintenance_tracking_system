cmake_minimum_required(VERSION 3.16)
project(vehicle_maintenance_tracking_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)
find_package(SQLite3 REQUIRED)

add_library(vmt_core STATIC
    src/models/date.cpp
    src/models/money.cpp
    src/models/owner.cpp
    src/models/mechanic.cpp
    src/models/vehicle.cpp
)
target_include_directories(vmt_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_options(vmt_core PRIVATE -Wall -Wextra -Wpedantic)

add_library(vmt_database INTERFACE)
target_link_libraries(vmt_database INTERFACE vmt_core SQLite::SQLite3)

add_executable(vmt_app src/main.cpp)
target_link_libraries(vmt_app PRIVATE vmt_core vmt_database Qt6::Widgets)
target_compile_options(vmt_app PRIVATE -Wall -Wextra -Wpedantic)
