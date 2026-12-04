#include "DroneController.h"

DroneController::DroneController(QObject *parent)
    : QObject(parent)
{
}

void DroneController::setConnected(bool v)
{
    if (m_connected == v)
        return;
    m_connected = v;
    setStatus(v ? QStringLiteral("Connected") : QStringLiteral("Disconnected"));
    emit connectedChanged();
}

void DroneController::setStatus(const QString &s)
{
    if (m_statusText == s)
        return;
    m_statusText = s;
    emit statusTextChanged();
}

void DroneController::setReply(const QString &s)
{
    m_lastReply = s;
    emit lastReplyChanged();
}

void DroneController::emitCommand(const QString &cmd)
{
    if (!m_connected)
        return;
    emit sendLine(cmd);
}

void DroneController::ingestLine(const QString &raw)
{
    const QString line = raw.trimmed();
    if (line.isEmpty())
        return;

    if (line.startsWith(QLatin1String("T,"))) {
        const TelemetryFrame f = DroneProtocol::parseTelemetry(line);
        if (f.valid) {
            m_t = f;
            emit telemetryChanged();
        }
        return;
    }

    setReply(line);

    if (line.startsWith(QLatin1String("CFG,US_STOP,")))
        m_usStopCm = line.section(QLatin1Char(','), 2).toInt();
    else if (line.startsWith(QLatin1String("CFG,LINE_TH,")))
        m_lineTh = line.section(QLatin1Char(','), 2).toInt();
    else if (line.startsWith(QLatin1String("CFG,LIGHT_TH,")))
        m_lightTh = line.section(QLatin1Char(','), 2).toInt();
    else if (line.startsWith(QLatin1String("CFG,TELEM,")))
        m_telemMs = line.section(QLatin1Char(','), 2).toInt();
    else if (line.startsWith(QLatin1String("OK,READY")) || line.startsWith(QLatin1String("INFO,")))
        setStatus(line);

    emit configChanged();
}

void DroneController::setMotors(int left, int right)
{
    emitCommand(DroneProtocol::motorCommand(qBound(-255, left, 255),
                                            qBound(-255, right, 255)));
}

void DroneController::setServo(int angle)
{
    emitCommand(DroneProtocol::servoCommand(angle));
}

void DroneController::setBuzzer(bool on)
{
    emitCommand(DroneProtocol::buzzerCommand(on));
}

void DroneController::beep(int ms)
{
    emitCommand(DroneProtocol::beepCommand(ms));
}

void DroneController::stop()
{
    emitCommand(DroneProtocol::stopCommand());
}

void DroneController::ping()
{
    emitCommand(DroneProtocol::pingCommand());
}

void DroneController::requestTelemetry()
{
    emitCommand(DroneProtocol::getCommand());
}

void DroneController::setUsStopCm(int v)
{
    v = qBound(0, v, 200);
    if (m_usStopCm == v)
        return;
    m_usStopCm = v;
    emit configChanged();
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("US_STOP"), v));
}

void DroneController::setLineThreshold(int v)
{
    v = qBound(0, v, 1023);
    if (m_lineTh == v)
        return;
    m_lineTh = v;
    emit configChanged();
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("LINE_TH"), v));
}

void DroneController::setLightThreshold(int v)
{
    v = qBound(0, v, 1023);
    if (m_lightTh == v)
        return;
    m_lightTh = v;
    emit configChanged();
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("LIGHT_TH"), v));
}

void DroneController::setTelemMs(int v)
{
    v = qBound(50, v, 2000);
    if (m_telemMs == v)
        return;
    m_telemMs = v;
    emit configChanged();
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("TELEM"), v));
}

void DroneController::applyConfig()
{
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("US_STOP"), m_usStopCm));
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("LINE_TH"), m_lineTh));
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("LIGHT_TH"), m_lightTh));
    emitCommand(DroneProtocol::cfgCommand(QStringLiteral("TELEM"), m_telemMs));
}
