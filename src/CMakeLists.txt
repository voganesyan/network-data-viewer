cmake_minimum_required(VERSION 3.16)
project(network-data-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(network-data-viewer
    main.cpp
    ui/MainWindow.cpp
    presentation/PostViewModel.cpp
    presentation/PostTableModel.cpp
    data/ApiClient.cpp
    data/PostRepository.cpp
    data/Cache.cpp
)

target_include_directories(network-data-viewer PRIVATE .)
target_link_libraries(network-data-viewer Qt6::Widgets Qt6::Network)

