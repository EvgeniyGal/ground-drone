#include "DroneController.h"
#include "SerialLink.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("Nanit"));
    app.setApplicationName(QStringLiteral("GroundDrone Desktop"));

    SerialLink serial;
    DroneController drone;

    QObject::connect(&serial, &SerialLink::lineReceived,
                     &drone, &DroneController::ingestLine);
    QObject::connect(&drone, &DroneController::sendLine,
                     &serial, &SerialLink::writeLine);
    QObject::connect(&serial, &SerialLink::openChanged, &drone, [&]() {
        drone.setConnected(serial.isOpen());
    });

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("serialLink"), &serial);
    engine.rootContext()->setContextProperty(QStringLiteral("drone"), &drone);

    const QUrl url(QStringLiteral("qrc:/qml/Main.qml"));
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated, &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
