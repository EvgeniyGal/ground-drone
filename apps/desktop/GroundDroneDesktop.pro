QT += quick quickcontrols2 serialport
CONFIG += c++17
TARGET = GroundDroneDesktop

INCLUDEPATH += $$PWD/src $$PWD/../shared

SOURCES += \
    src/main.cpp \
    src/SerialLink.cpp \
    ../shared/DroneProtocol.cpp \
    ../shared/DroneController.cpp

HEADERS += \
    src/SerialLink.h \
    ../shared/DroneProtocol.h \
    ../shared/DroneController.h

RESOURCES += qml.qrc
