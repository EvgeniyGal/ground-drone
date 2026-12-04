#pragma once

#include <QObject>
#include <QTcpSocket>
#include <QTimer>

class TcpLink : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool open READ isOpen NOTIFY openChanged)
    Q_PROPERTY(QString host READ host WRITE setHost NOTIFY hostChanged)
    Q_PROPERTY(int port READ port WRITE setPort NOTIFY portChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit TcpLink(QObject *parent = nullptr);

    bool isOpen() const;
    QString host() const { return m_host; }
    int port() const { return m_port; }
    QString status() const { return m_status; }

    void setHost(const QString &h);
    void setPort(int p);

    Q_INVOKABLE void connectToDrone();
    Q_INVOKABLE void disconnectFromDrone();
    Q_INVOKABLE void writeLine(const QString &line);

signals:
    void lineReceived(const QString &line);
    void openChanged();
    void hostChanged();
    void portChanged();
    void statusChanged();
    void errorOccurred(const QString &message);

private:
    void onReadyRead();
    void setStatus(const QString &s);

    QTcpSocket m_socket;
    QByteArray m_buffer;
    QString m_host = QStringLiteral("192.168.4.1");
    int m_port = 4210;
    QString m_status = QStringLiteral("Disconnected");
};
