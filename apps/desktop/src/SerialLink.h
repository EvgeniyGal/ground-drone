#pragma once

#include <QObject>
#include <QSerialPort>
#include <QStringList>

class SerialLink : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList ports READ ports NOTIFY portsChanged)
    Q_PROPERTY(bool open READ isOpen NOTIFY openChanged)
    Q_PROPERTY(QString portName READ portName NOTIFY openChanged)

public:
    explicit SerialLink(QObject *parent = nullptr);

    QStringList ports() const { return m_ports; }
    bool isOpen() const { return m_port.isOpen(); }
    QString portName() const { return m_port.portName(); }

    Q_INVOKABLE void refreshPorts();
    Q_INVOKABLE bool connectPort(const QString &name, int baud = 115200);
    Q_INVOKABLE void disconnectPort();
    Q_INVOKABLE void writeLine(const QString &line);

signals:
    void lineReceived(const QString &line);
    void portsChanged();
    void openChanged();
    void errorOccurred(const QString &message);

private:
    void onReadyRead();

    QSerialPort m_port;
    QStringList m_ports;
    QByteArray m_buffer;
};
