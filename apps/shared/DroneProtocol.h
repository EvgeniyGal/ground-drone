#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

struct TelemetryFrame {
    int usCm = -1;
    int lineLA = 0;
    int lineLD = 0;
    int lineRA = 0;
    int lineRD = 0;
    int lightA = 0;
    int lightD = 0;
    int ir = 0;
    int ax = 0, ay = 0, az = 0;
    int gx = 0, gy = 0, gz = 0;
    double tempC = 0.0;
    int servo = 90;
    int motorL = 0;
    int motorR = 0;
    bool valid = false;
};

class DroneProtocol
{
public:
    static TelemetryFrame parseTelemetry(const QString &line);
    static QString motorCommand(int left, int right);
    static QString servoCommand(int angle);
    static QString buzzerCommand(bool on);
    static QString beepCommand(int ms);
    static QString cfgCommand(const QString &key, int value);
    static QString stopCommand();
    static QString pingCommand();
    static QString getCommand();
};
