#include "TcpLink.h"

TcpLink::TcpLink(QObject *parent)
    : QObject(parent)
{
    m_socket.setSocketOption(QAbstractSocket::LowDelayOption, 1);

    connect(&m_socket, &QTcpSocket::readyRead, this, &TcpLink::onReadyRead);
    connect(&m_socket, &QTcpSocket::connected, this, [this]() {
        setStatus(QStringLiteral("Connected"));
        emit openChanged();
    });
    connect(&m_socket, &QTcpSocket::disconnected, this, [this]() {
        setStatus(QStringLiteral("Disconnected"));
        m_buffer.clear();
        emit openChanged();
    });
    connect(&m_socket, &QTcpSocket::errorOccurred, this,
            [this](QAbstractSocket::SocketError) {
                emit errorOccurred(m_socket.errorString());
                setStatus(m_socket.errorString());
                emit openChanged();
            });
}

bool TcpLink::isOpen() const
{
    return m_socket.state() == QAbstractSocket::ConnectedState;
}

void TcpLink::setHost(const QString &h)
{
    if (m_host == h)
        return;
    m_host = h;
    emit hostChanged();
}

void TcpLink::setPort(int p)
{
    if (m_port == p)
        return;
    m_port = p;
    emit portChanged();
}

void TcpLink::setStatus(const QString &s)
{
    if (m_status == s)
        return;
    m_status = s;
    emit statusChanged();
}

void TcpLink::connectToDrone()
{
    if (m_socket.state() != QAbstractSocket::UnconnectedState)
        m_socket.abort();
    setStatus(QStringLiteral("Connecting…"));
    m_socket.connectToHost(m_host, quint16(m_port));
}

void TcpLink::disconnectFromDrone()
{
    m_socket.disconnectFromHost();
    if (m_socket.state() != QAbstractSocket::UnconnectedState)
        m_socket.abort();
    setStatus(QStringLiteral("Disconnected"));
    emit openChanged();
}

void TcpLink::writeLine(const QString &line)
{
    if (!isOpen())
        return;
    QByteArray data = line.toUtf8();
    if (!data.endsWith('\n'))
        data.append('\n');
    m_socket.write(data);
}

void TcpLink::onReadyRead()
{
    m_buffer.append(m_socket.readAll());
    int idx;
    while ((idx = m_buffer.indexOf('\n')) >= 0) {
        QByteArray chunk = m_buffer.left(idx);
        m_buffer.remove(0, idx + 1);
        if (chunk.endsWith('\r'))
            chunk.chop(1);
        emit lineReceived(QString::fromUtf8(chunk));
    }
}
