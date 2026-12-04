cmake_minimum_required(VERSION 3.21)
project(GroundDroneAndroid VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Network QuickControls2)

qt_add_executable(GroundDroneAndroid
    src/main.cpp
    src/TcpLink.cpp
    src/TcpLink.h
    ../shared/DroneProtocol.cpp
    ../shared/DroneProtocol.h
    ../shared/DroneController.cpp
    ../shared/DroneController.h
    qml.qrc
)

target_include_directories(GroundDroneAndroid PRIVATE src ../shared)

target_link_libraries(GroundDroneAndroid PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Network
    Qt6::QuickControls2
)

if(ANDROID)
    set_target_properties(GroundDroneAndroid PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
    )
endif()
