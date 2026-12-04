cmake_minimum_required(VERSION 3.21)
project(GroundDroneDesktop VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick SerialPort QuickControls2)

qt_add_executable(GroundDroneDesktop WIN32
    src/main.cpp
    src/SerialLink.cpp
    src/SerialLink.h
    ../shared/DroneProtocol.cpp
    ../shared/DroneProtocol.h
    ../shared/DroneController.cpp
    ../shared/DroneController.h
    qml.qrc
)

target_include_directories(GroundDroneDesktop PRIVATE src ../shared)

# Prevent an extra console window ("black window") on Windows.
set_target_properties(GroundDroneDesktop PROPERTIES WIN32_EXECUTABLE TRUE)

target_link_libraries(GroundDroneDesktop PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::SerialPort
    Qt6::QuickControls2
)

install(TARGETS GroundDroneDesktop RUNTIME DESTINATION bin)
