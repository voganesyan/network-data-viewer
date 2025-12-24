cmake_minimum_required(VERSION 3.16)
project(network-data-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(network-data-viewer)

file(GLOB SOURCES "*.cpp")
file(GLOB HEADERS "*.h")

target_sources(network-data-viewer PRIVATE ${SOURCES} ${HEADERS})
target_compile_features(network-data-viewer PRIVATE cxx_std_20)
target_link_libraries(network-data-viewer Qt6::Widgets Qt6::Network)

