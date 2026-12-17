include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

if(MSVC AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
    option(VMT_FETCH_QT "Download prebuilt Qt 6.8.3 for MSVC x64" ON)
endif()

if(VMT_FETCH_QT)
    include("${CMAKE_CURRENT_LIST_DIR}/WindowsQt.cmake")
else()
    find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)
endif()

find_package(SQLite3 QUIET)

if(TARGET SQLite3::SQLite3)
    set(VMT_SQLITE_TARGET SQLite3::SQLite3)
elseif(TARGET SQLite::SQLite3)
    set(VMT_SQLITE_TARGET SQLite::SQLite3)
else()
    FetchContent_Declare(sqlite
        URL https://www.sqlite.org/2025/sqlite-amalgamation-3500400.zip
        URL_HASH SHA256=1d3049dd0f830a025a53105fc79fd2ab9431aea99e137809d064d8ee8356b032)
    FetchContent_MakeAvailable(sqlite)

    add_library(vmt_sqlite STATIC "${sqlite_SOURCE_DIR}/sqlite3.c")
    target_include_directories(vmt_sqlite PUBLIC "${sqlite_SOURCE_DIR}")
    set(VMT_SQLITE_TARGET vmt_sqlite)
endif()
