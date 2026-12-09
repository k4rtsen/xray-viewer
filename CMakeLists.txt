cmake_minimum_required(VERSION 3.16)
project(xray-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(xray-viewer
    src/main.cpp
    src/XrayImage.h
    src/XrayImage.cpp
    src/GrayImage.h
    src/GrayImage.cpp
    src/ToneMapper.h
    src/ToneMapper.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/ImageViewer.h
    src/ImageViewer.cpp
    src/QtBridge.h
    src/QtBridge.cpp
    src/EditorDialog.h
    src/EditorDialog.cpp
    src/EditorWorker.h
    src/EditorWorker.cpp
)

target_compile_options(xray-viewer PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
target_link_libraries(xray-viewer PRIVATE Qt6::Widgets)