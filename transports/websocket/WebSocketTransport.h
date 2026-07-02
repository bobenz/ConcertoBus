#pragma once
#include "IBusTransport.h"
#include <QHash>

class QWebSocketServer;
class QWebSocket;

class WebSocketTransport : public IBusTransport
{
    Q_OBJECT
    Q_INTERFACES(IBusTransport)
    Q_PLUGIN_METADATA(IID IBusTransport_IID FILE "WebSocketTransport.json")
public:
    explicit WebSocketTransport(QObject *parent = nullptr);

    // IBusTransport
    IBusTransport *createInstance(QObject *parent = nullptr) override;
    bool start(const QVariantMap &config) override;
    void send(ClientId id, const QByteArray &json) override;
    void closeClient(ClientId id) override;

private slots:
    void onNewConnection();
    void onTextMessageReceived(const QString &message);
    void onDisconnected();

private:
    QWebSocket *socketFor(ClientId id) const;

    QWebSocketServer *m_server;
    QHash<ClientId, QWebSocket *> m_sockets;
};
