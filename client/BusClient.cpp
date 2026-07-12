#include "BusClient.h"

#include <QJsonDocument>
#include <QTcpSocket>

BusClient::BusClient(QObject *parent)
    : AbstractBusClient(parent)
    , m_socket(new QTcpSocket(this))
{
    connect(m_socket, &QTcpSocket::connected,    this, &BusClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &BusClient::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead,    this, &BusClient::onReadyRead);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &BusClient::onError);
}

void BusClient::setHost(const QString &h)
{
    if (m_host == h) return;
    m_host = h;
    emit hostChanged();
}

void BusClient::setPort(int p)
{
    if (m_port == p) return;
    m_port = p;
    emit portChanged();
}

void BusClient::setName(const QString &n)
{
    if (m_name == n) return;
    m_name = n;
    emit nameChanged();
    if (isConnected() && !n.isEmpty())
        sendCmd(makeRegisterCmd(n));
}

bool BusClient::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

void BusClient::connectToBus()
{
    if (isConnected()) return;
    m_socket->connectToHost(m_host, static_cast<quint16>(m_port));
}

void BusClient::subscribe(const QString &tag)
{
    sendCmd(makeSubscribeCmd(tag));
}

void BusClient::unsubscribe(const QString &tag)
{
    sendCmd(makeUnsubscribeCmd(tag));
}

void BusClient::publish(const QString &to, const QJsonObject &data)
{
    sendCmd(makePublishCmd(to, data));
}

void BusClient::launch(const QString &name)
{
    sendCmd(makeLaunchCmd(name));
}

void BusClient::injectQml(const QString &target, const QString &name,
                           const QString &url, const QString &source)
{
    sendCmd(makeInjectCmd(target, name, url, source));
}

void BusClient::onConnected()
{
    if (!m_name.isEmpty()) {
        sendCmd(makeRegisterCmd(m_name));
    }
    // connectedChanged() is emitted from processLine() on {"ok":true}
}

void BusClient::onDisconnected()
{
    m_registered = false;
    emit connectedChanged();
}

void BusClient::onReadyRead()
{
    m_buffer += m_socket->readAll();
    int nl;
    while ((nl = m_buffer.indexOf('\n')) != -1) {
        const QByteArray line = m_buffer.left(nl).trimmed();
        m_buffer.remove(0, nl + 1);
        if (!line.isEmpty())
            processLine(line);
    }
}

void BusClient::onError(QAbstractSocket::SocketError)
{
    emit errorOccurred(m_socket->errorString());
}

void BusClient::sendCmd(const QJsonObject &cmd)
{
    if (!isConnected()) return;
    m_socket->write(QJsonDocument(cmd).toJson(QJsonDocument::Compact) + '\n');
}

void BusClient::processLine(const QByteArray &line)
{
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(line, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) return;

    dispatchIncoming(doc.object());
}
