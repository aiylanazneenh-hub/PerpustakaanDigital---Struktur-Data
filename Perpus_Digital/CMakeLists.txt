cmake_minimum_required(VERSION 3.16)

set(NAMA_APP PerpustakaanDigital)

project(${NAMA_APP} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

file(GLOB SEMUA_SUMBER CONFIGURE_DEPENDS *.cpp *.h)

add_executable(${NAMA_APP} ${SEMUA_SUMBER})

target_link_libraries(${NAMA_APP} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
set_target_properties(${NAMA_APP} PROPERTIES WIN32_EXECUTABLE ON)