#include "InProcessTransport.h"
#include "../client/InProcessBusClient.h"
#include "../client/LaunchSpec.h"

#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlError>
#include <QScopedPointer>
#include <QUrl>
#include <QWindow>
#include <QtQml>

InProcessTransport::InProcessTransport(QObject *parent) : IBusTransport(parent)
{
    // LaunchSpec is normally auto-registered by the ConcertoBus QML module, but
    // this transport links the plain client sources directly (like client.exe
    // does), so register it once, process-wide, exactly as client/host/main.cpp does.
    static bool registered = false;
    if (!registered) {
        qmlRegisterType<LaunchSpec>("ConcertoBus", 1, 0, "LaunchSpec");
        registered = true;
    }
}

InProcessTransport::~InProcessTransport()
{
    const QStringList names = m_apps.keys();
    for (const QString &name : names)
        kill(name);
}

IBusTransport *InProcessTransport::createInstance(QObject *parent)
{
    return new InProcessTransport(parent);
}

bool InProcessTransport::start(const QVariantMap &)
{
    return true;
}

void InProcessTransport::send(ClientId id, const QByteArray &json)
{
    if (InProcessBusClient *client = m_clients.value(id, nullptr))
        client->deliver(json);
}

void InProcessTransport::closeClient(ClientId id)
{
    const QString name = m_names.value(id);
    if (!name.isEmpty())
        kill(name);
}

bool InProcessTransport::launch(const QString &name, const QString &launchQmlPath)
{
    if (m_apps.contains(name))
        return true; // already running

    auto *engine = new QQmlApplicationEngine();

    // Load Launch.qml via QQmlComponent so LaunchSpec::componentComplete() fires
    // on this real engine (adding launchDir + importPaths) without making the
    // spec a root object — mirrors client/host/main.cpp's sequence exactly.
    QQmlComponent specComp(engine, QUrl::fromLocalFile(launchQmlPath));
    if (specComp.isError()) {
        for (const QQmlError &e : specComp.errors())
            qWarning() << "[InProcessTransport]" << e.toString();
        delete engine;
        return false;
    }
    QScopedPointer<QObject> specObj(specComp.create());
    auto *spec = qobject_cast<LaunchSpec *>(specObj.data());
    if (!spec) {
        qWarning() << "[InProcessTransport] Root of" << launchQmlPath << "is not a LaunchSpec";
        delete engine;
        return false;
    }

    auto *client = new InProcessBusClient(this, engine);
    const ClientId id = reinterpret_cast<ClientId>(client);

    AppInstance inst;
    inst.engine = engine;
    inst.client = client;
    inst.id     = id;
    m_apps.insert(name, inst);
    m_clients.insert(id, client);
    m_names.insert(id, name);

    // Must fire before connectToBus() sends "register" — BusCore's addTransport()
    // populates its ClientId -> transport map synchronously off this signal, and
    // needs it in place before any reply is routed back through send().
    emit clientConnected(id);

    engine->rootContext()->setContextProperty(QStringLiteral("busClient"), client);

    client->setName(spec->name());
    client->connectToBus();
    for (const QString &tag : spec->subscribes())
        client->subscribe(tag);

    const QString launchDir = QFileInfo(launchQmlPath).absoluteDir().absolutePath();
    const QString mainPath  = QDir(launchDir).absoluteFilePath(spec->mainQml());
    engine->load(QUrl::fromLocalFile(mainPath));
    if (engine->rootObjects().isEmpty())
        qWarning() << "[InProcessTransport] Failed to load mainQml for" << name << ":" << mainPath;

    return true;
}

void InProcessTransport::kill(const QString &name)
{
    auto it = m_apps.find(name);
    if (it == m_apps.end()) return;

    const AppInstance inst = it.value();
    m_apps.erase(it);
    m_clients.remove(inst.id);
    m_names.remove(inst.id);

    // Close any top-level window before tearing down the engine so the platform
    // window doesn't get destroyed mid-teardown.
    for (QObject *root : inst.engine->rootObjects()) {
        if (auto *window = qobject_cast<QWindow *>(root))
            window->close();
    }

    emit clientDisconnected(inst.id);
    delete inst.engine; // also deletes InProcessBusClient, parented to the engine
}

bool InProcessTransport::isRunning(const QString &name) const
{
    return m_apps.contains(name);
}

void InProcessTransport::receiveFromClient(InProcessBusClient *client, const QByteArray &json)
{
    emit messageReceived(reinterpret_cast<ClientId>(client), json);
}
