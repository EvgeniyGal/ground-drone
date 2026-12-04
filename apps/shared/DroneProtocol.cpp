#include "DroneProtocol.h"

TelemetryFrame DroneProtocol::parseTelemetry(const QString &line)
{
    TelemetryFrame f;
    if (!line.startsWith(QLatin1String("T,")))
        return f;

    const QStringList p = line.split(QLatin1Char(','));
    // T + 18 fields = 19 parts
    if (p.size() < 19)
        return f;

    auto num = [&](int i) { return p[i].trimmed().toInt(); };

    f.usCm = num(1);
    f.lineLA = num(2);
    f.lineLD = num(3);
    f.lineRA = num(4);
    f.lineRD = num(5);
    f.lightA = num(6);
    f.lightD = num(7);
    f.ir = num(8);
    f.ax = num(9);
    f.ay = num(10);
    f.az = num(11);
    f.gx = num(12);
    f.gy = num(13);
    f.gz = num(14);
    f.tempC = num(15) / 10.0;
    f.servo = num(16);
    f.motorL = num(17);
    f.motorR = num(18);
    f.valid = true;
    return f;
}

QString DroneProtocol::motorCommand(int left, int right)
{
    return QStringLiteral("M,%1,%2").arg(left).arg(right);
}

QString DroneProtocol::servoCommand(int angle)
{
    return QStringLiteral("S,%1").arg(qBound(0, angle, 180));
}

QString DroneProtocol::buzzerCommand(bool on)
{
    return QStringLiteral("B,%1").arg(on ? 1 : 0);
}

QString DroneProtocol::beepCommand(int ms)
{
    return QStringLiteral("BEEP,%1").arg(qBound(1, ms, 5000));
}

QString DroneProtocol::cfgCommand(const QString &key, int value)
{
    return QStringLiteral("CFG,%1,%2").arg(key.toUpper(), QString::number(value));
}

QString DroneProtocol::stopCommand()
{
    return QStringLiteral("STOP");
}

QString DroneProtocol::pingCommand()
{
    return QStringLiteral("PING");
}

QString DroneProtocol::getCommand()
{
    return QStringLiteral("GET");
}
