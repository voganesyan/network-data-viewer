cmake_minimum_required(VERSION 3.16)
project(network-data-viewer LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_library(viewer_core STATIC ApiClient.cpp Cache.cpp PostJson.cpp PostRepository.cpp PostTableModel.cpp)
target_compile_features(viewer_core PUBLIC cxx_std_20)
target_include_directories(viewer_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(viewer_core PUBLIC Qt6::Network)

add_executable(network-data-viewer main.cpp MainWindow.cpp)
target_link_libraries(network-data-viewer PRIVATE viewer_core Qt6::Widgets)

option(BUILD_TESTING "Build the viewer tests" OFF)
include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(viewer_tests ../tests/PostRepositoryTest.cpp MainWindow.cpp)
    target_link_libraries(viewer_tests PRIVATE viewer_core Qt6::Widgets Qt6::Test)
    add_test(NAME viewer_tests COMMAND viewer_tests)
    set_tests_properties(viewer_tests PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
