cmake_minimum_required(VERSION 3.16)

project(FileViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets VS Code IntelliSense see the Qt headers

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

add_executable(FileViewer
    main.cpp
    frontend/MainWindow.cpp
    frontend/MainWindow.h
    frontend/MainWindow.ui
    frontend/Highlighter.cpp
    frontend/Highlighter.h
    resources.qrc
)

target_link_libraries(FileViewer PRIVATE Qt6::Widgets)

set_target_properties(FileViewer PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
