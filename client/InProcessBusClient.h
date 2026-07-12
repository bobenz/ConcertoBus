#pragma once
#include "AbstractBusClient.h"

class InProcessTransport;

// AbstractBusClient implementation for apps hosted directly inside the daemon's
// own process (one QQmlEngine per app) instead of over a real stdio/tcp pipe.
// Outgoing commands go straight to the owning InProcessTransport via a plain
// function call; deliver() is called back for daemon->client pushes/replies.
class InProcessBusClient : public AbstractBusClient
{
    Q_OBJECT

public:
    explicit InProcessBusClient(InProcessTransport *transport, QObject *parent = nullptr);

    // AbstractBusClient
    QString name() const override { return m_name; }
    void setName(const QString &name) override;

    Q_INVOKABLE void connectToBus() override;
    Q_INVOKABLE void subscribe(const QString &tag) override;
    Q_INVOKABLE void unsubscribe(const QString &tag) override;
    Q_INVOKABLE void publish(const QString &to, const QJsonObject &data) override;
    Q_INVOKABLE void launch(const QString &name) override;
    Q_INVOKABLE void injectQml(const QString &target, const QString &name,
                               const QString &url = {}, const QString &source = {}) override;

    // Called by InProcessTransport::send() to deliver one daemon->client message.
    void deliver(const QByteArray &json);

private:
    void sendJson(const QJsonObject &obj);

    InProcessTransport *m_transport;
    QString m_name;
};
