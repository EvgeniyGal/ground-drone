#include "SerialLink.h"

#include <QSerialPortInfo>

SerialLink::SerialLink(QObject *parent)
    : QObject(parent)
{
    connect(&m_port, &QSerialPort::readyRead, this, &SerialLink::onReadyRead);
    connect(&m_port, &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError e) {
        if (e == QSerialPort::NoError)
            return;
        emit errorOccurred(m_port.errorString());
    });
    refreshPorts();
}

void SerialLink::refreshPorts()
{
    m_ports.clear();
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos)
        m_ports << info.portName();
    emit portsChanged();
}

bool SerialLink::connectPort(const QString &name, int baud)
{
    if (m_port.isOpen())
        m_port.close();

    m_port.setPortName(name);
    m_port.setBaudRate(baud);
    m_port.setDataBits(QSerialPort::Data8);
    m_port.setParity(QSerialPort::NoParity);
    m_port.setStopBits(QSerialPort::OneStop);
    m_port.setFlowControl(QSerialPort::NoFlowControl);

    if (!m_port.open(QIODevice::ReadWrite)) {
        emit errorOccurred(m_port.errorString());
        emit openChanged();
        return false;
    }

    m_buffer.clear();
    emit openChanged();
    return true;
}

void SerialLink::disconnectPort()
{
    if (m_port.isOpen())
        m_port.close();
    m_buffer.clear();
    emit openChanged();
}

void SerialLink::writeLine(const QString &line)
{
    if (!m_port.isOpen())
        return;
    QByteArray data = line.toUtf8();
    if (!data.endsWith('\n'))
        data.append('\n');
    m_port.write(data);
}

void SerialLink::onReadyRead()
{
    m_buffer.append(m_port.readAll());
    int idx;
    while ((idx = m_buffer.indexOf('\n')) >= 0) {
        QByteArray chunk = m_buffer.left(idx);
        m_buffer.remove(0, idx + 1);
        if (chunk.endsWith('\r'))
            chunk.chop(1);
        emit lineReceived(QString::fromUtf8(chunk));
    }
}
