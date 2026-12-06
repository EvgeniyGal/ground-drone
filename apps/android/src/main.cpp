#include "DroneController.h"
#include "TcpLink.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("Nanit"));
    app.setApplicationName(QStringLiteral("GroundDrone"));
    QQuickStyle::setStyle(QStringLiteral("Material"));

    TcpLink link;
    DroneController drone;

    QObject::connect(&link, &TcpLink::lineReceived,
                     &drone, &DroneController::ingestLine);
    QObject::connect(&drone, &DroneController::sendLine,
                     &link, &TcpLink::writeLine);
    QObject::connect(&link, &TcpLink::openChanged, &drone, [&]() {
        drone.setConnected(link.isOpen());
    });

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("tcpLink"), &link);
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
