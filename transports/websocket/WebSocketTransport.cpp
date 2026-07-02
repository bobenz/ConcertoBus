#include "WebSocketTransport.h"
#include <QWebSocketServer>
#include <QWebSocket>

WebSocketTransport::WebSocketTransport(QObject *parent)
    : IBusTransport(parent)
    , m_server(new QWebSocketServer(QStringLiteral("ConcertoBus"),
                                    QWebSocketServer::NonSecureMode, this))
{
    connect(m_server, &QWebSocketServer::newConnection,
            this, &WebSocketTransport::onNewConnection);
}

IBusTransport *WebSocketTransport::createInstance(QObject *parent)
{
    return new WebSocketTransport(parent);
}

bool WebSocketTransport::start(const QVariantMap &config)
{
    const quint16 port = static_cast<quint16>(
        config.value(QStringLiteral("port"), 49153).toInt());
    if (!m_server->listen(QHostAddress::Any, port)) {
        qWarning("WebSocketTransport: cannot listen on port %u: %s",
                 port, qPrintable(m_server->errorString()));
        return false;
    }
    qInfo("WebSocketTransport: listening on port %u", m_server->serverPort());
    return true;
}

void WebSocketTransport::send(ClientId id, const QByteArray &json)
{
    if (QWebSocket *ws = socketFor(id))
        ws->sendTextMessage(QString::fromUtf8(json));
}

void WebSocketTransport::closeClient(ClientId id)
{
    if (QWebSocket *ws = socketFor(id))
        ws->close();
}

void WebSocketTransport::onNewConnection()
{
    while (m_server->hasPendingConnections()) {
        QWebSocket *ws = m_server->nextPendingConnection();
        const ClientId id = static_cast<ClientId>(quintptr(ws));
        m_sockets.insert(id, ws);

        connect(ws, &QWebSocket::textMessageReceived,
                this, &WebSocketTransport::onTextMessageReceived);
        connect(ws, &QWebSocket::disconnected,
                this, &WebSocketTransport::onDisconnected);

        emit clientConnected(id);
    }
}

void WebSocketTransport::onTextMessageReceived(const QString &message)
{
    auto *ws = qobject_cast<QWebSocket *>(sender());
    if (!ws) return;
    const ClientId id = static_cast<ClientId>(quintptr(ws));
    emit messageReceived(id, message.toUtf8());
}

void WebSocketTransport::onDisconnected()
{
    auto *ws = qobject_cast<QWebSocket *>(sender());
    if (!ws) return;
    const ClientId id = static_cast<ClientId>(quintptr(ws));
    m_sockets.remove(id);
    ws->deleteLater();
    emit clientDisconnected(id);
}

QWebSocket *WebSocketTransport::socketFor(ClientId id) const
{
    return m_sockets.value(id, nullptr);
}
