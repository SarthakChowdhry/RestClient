cmake_minimum_required(VERSION 3.20)

project(test
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
find_package(cpr REQUIRED)

pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)
pkg_check_modules(ADWAITA REQUIRED IMPORTED_TARGET libadwaita-1)
pkg_check_modules(GTKSOURCEVIEW REQUIRED IMPORTED_TARGET gtksourceview-5)

set(CMAKE_BUILD_TYPE Debug)

add_executable(test
    src/main.cpp
)

target_link_libraries(test
    PRIVATE
        PkgConfig::GTKMM
        PkgConfig::ADWAITA
        PkgConfig::GTKSOURCEVIEW
        cpr::cpr
)
