QT += quick quickcontrols2 network
CONFIG += c++17
TARGET = GroundDroneAndroid

INCLUDEPATH += $$PWD/src $$PWD/../shared

SOURCES += \
    src/main.cpp \
    src/TcpLink.cpp \
    ../shared/DroneProtocol.cpp \
    ../shared/DroneController.cpp

HEADERS += \
    src/TcpLink.h \
    ../shared/DroneProtocol.h \
    ../shared/DroneController.h

RESOURCES += qml.qrc

android {
    ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android
}
