#pragma once
#include "IBusTransport.h"
#include "IInProcessHost.h"
#include <QHash>
#include <QString>

class QQmlApplicationEngine;
class InProcessBusClient;

// IBusTransport implementation for apps hosted directly inside the daemon's own
// process (one QQmlEngine per app) instead of over a real stdio/tcp/websocket
// pipe. ProcessManager drives it through the IInProcessHost seam; BusCore drives
// it through IBusTransport exactly like any other transport, via addTransport() —
// no BusCore changes were needed to support this mode.
class InProcessTransport : public IBusTransport, public IInProcessHost
{
    Q_OBJECT
public:
    explicit InProcessTransport(QObject *parent = nullptr);
    ~InProcessTransport() override;

    // IBusTransport
    IBusTransport *createInstance(QObject *parent = nullptr) override;
    bool start(const QVariantMap &config) override;
    void send(ClientId id, const QByteArray &json) override;
    void closeClient(ClientId id) override;

    // IInProcessHost
    bool launch(const QString &name, const QString &launchQmlPath) override;
    void kill(const QString &name) override;
    bool isRunning(const QString &name) const override;

    // Called by InProcessBusClient to send a command toward the daemon.
    void receiveFromClient(InProcessBusClient *client, const QByteArray &json);

private:
    struct AppInstance {
        QQmlApplicationEngine *engine = nullptr;
        InProcessBusClient    *client = nullptr;
        ClientId                id    = 0;
    };

    QHash<QString, AppInstance>           m_apps;    // app name -> instance
    QHash<ClientId, InProcessBusClient *> m_clients; // id -> client, for send()
    QHash<ClientId, QString>              m_names;   // id -> app name, for closeClient()
};
