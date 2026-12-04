#pragma once

#include "DroneProtocol.h"

#include <QObject>
#include <QString>

/**
 * Shared QML-facing drone state machine.
 * Transport (serial / TCP) injects lines via ingestLine() and
 * receives outgoing commands through the sendLine signal.
 */
class DroneController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected WRITE setConnected NOTIFY connectedChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY statusTextChanged)
    Q_PROPERTY(QString lastReply READ lastReply NOTIFY lastReplyChanged)

    Q_PROPERTY(int usCm READ usCm NOTIFY telemetryChanged)
    Q_PROPERTY(int lineLA READ lineLA NOTIFY telemetryChanged)
    Q_PROPERTY(int lineLD READ lineLD NOTIFY telemetryChanged)
    Q_PROPERTY(int lineRA READ lineRA NOTIFY telemetryChanged)
    Q_PROPERTY(int lineRD READ lineRD NOTIFY telemetryChanged)
    Q_PROPERTY(int lightA READ lightA NOTIFY telemetryChanged)
    Q_PROPERTY(int lightD READ lightD NOTIFY telemetryChanged)
    Q_PROPERTY(int ir READ ir NOTIFY telemetryChanged)
    Q_PROPERTY(int ax READ ax NOTIFY telemetryChanged)
    Q_PROPERTY(int ay READ ay NOTIFY telemetryChanged)
    Q_PROPERTY(int az READ az NOTIFY telemetryChanged)
    Q_PROPERTY(int gx READ gx NOTIFY telemetryChanged)
    Q_PROPERTY(int gy READ gy NOTIFY telemetryChanged)
    Q_PROPERTY(int gz READ gz NOTIFY telemetryChanged)
    Q_PROPERTY(double tempC READ tempC NOTIFY telemetryChanged)
    Q_PROPERTY(int servoAngle READ servoAngle NOTIFY telemetryChanged)
    Q_PROPERTY(int motorL READ motorL NOTIFY telemetryChanged)
    Q_PROPERTY(int motorR READ motorR NOTIFY telemetryChanged)

    Q_PROPERTY(int usStopCm READ usStopCm WRITE setUsStopCm NOTIFY configChanged)
    Q_PROPERTY(int lineThreshold READ lineThreshold WRITE setLineThreshold NOTIFY configChanged)
    Q_PROPERTY(int lightThreshold READ lightThreshold WRITE setLightThreshold NOTIFY configChanged)
    Q_PROPERTY(int telemMs READ telemMs WRITE setTelemMs NOTIFY configChanged)

public:
    explicit DroneController(QObject *parent = nullptr);

    bool connected() const { return m_connected; }
    void setConnected(bool v);
    QString statusText() const { return m_statusText; }
    QString lastReply() const { return m_lastReply; }

    int usCm() const { return m_t.usCm; }
    int lineLA() const { return m_t.lineLA; }
    int lineLD() const { return m_t.lineLD; }
    int lineRA() const { return m_t.lineRA; }
    int lineRD() const { return m_t.lineRD; }
    int lightA() const { return m_t.lightA; }
    int lightD() const { return m_t.lightD; }
    int ir() const { return m_t.ir; }
    int ax() const { return m_t.ax; }
    int ay() const { return m_t.ay; }
    int az() const { return m_t.az; }
    int gx() const { return m_t.gx; }
    int gy() const { return m_t.gy; }
    int gz() const { return m_t.gz; }
    double tempC() const { return m_t.tempC; }
    int servoAngle() const { return m_t.servo; }
    int motorL() const { return m_t.motorL; }
    int motorR() const { return m_t.motorR; }

    int usStopCm() const { return m_usStopCm; }
    int lineThreshold() const { return m_lineTh; }
    int lightThreshold() const { return m_lightTh; }
    int telemMs() const { return m_telemMs; }

    void setUsStopCm(int v);
    void setLineThreshold(int v);
    void setLightThreshold(int v);
    void setTelemMs(int v);

    Q_INVOKABLE void ingestLine(const QString &line);
    Q_INVOKABLE void setMotors(int left, int right);
    Q_INVOKABLE void setServo(int angle);
    Q_INVOKABLE void setBuzzer(bool on);
    Q_INVOKABLE void beep(int ms = 200);
    Q_INVOKABLE void stop();
    Q_INVOKABLE void ping();
    Q_INVOKABLE void requestTelemetry();
    Q_INVOKABLE void applyConfig();

signals:
    void sendLine(const QString &line);
    void connectedChanged();
    void statusTextChanged();
    void lastReplyChanged();
    void telemetryChanged();
    void configChanged();

private:
    void emitCommand(const QString &cmd);
    void setStatus(const QString &s);
    void setReply(const QString &s);

    bool m_connected = false;
    QString m_statusText = QStringLiteral("Disconnected");
    QString m_lastReply;
    TelemetryFrame m_t;
    int m_usStopCm = 15;
    int m_lineTh = 512;
    int m_lightTh = 512;
    int m_telemMs = 100;
};
