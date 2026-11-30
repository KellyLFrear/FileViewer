cmake_minimum_required(VERSION 3.16)

project(FileViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(FileViewer
    main.cpp
    frontend/MainWindow.cpp
    frontend/MainWindow.h
    frontend/MainWindow.ui
)

target_link_libraries(FileViewer PRIVATE Qt6::Widgets)