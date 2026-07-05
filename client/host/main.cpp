#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QDir>
#include <QFileInfo>
#include <QTimer>
#include <QUrl>
#include <QtQml>

#ifdef Q_OS_WIN
#  include <windows.h>
static bool stdinIsPipe()
{
    return GetFileType(GetStdHandle(STD_INPUT_HANDLE)) == FILE_TYPE_PIPE;
}
#else
#  include <unistd.h>
static bool stdinIsPipe() { return !isatty(fileno(stdin)); }
#endif

#include "../AbstractBusClient.h"
#include "../BusClient.h"
#include "../LaunchSpec.h"
#include "../StdioBusClient.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    if (argc < 2) {
        qCritical("Usage: client <path/to/Launch.qml>");
        return 1;
    }

    const QFileInfo launchInfo(QString::fromLocal8Bit(argv[1]));
    if (!launchInfo.exists()) {
        qCritical("Launch.qml not found: %s", argv[1]);
        return 1;
    }
    const QString launchDir = launchInfo.absoluteDir().absolutePath();

    // Phase 1 — pre-read LaunchSpec to get transport / name / attachTo
    //           before creating the bus client and the real engine.
    QQmlEngine specEngine;
    qmlRegisterType<LaunchSpec>("ConcertoBus", 1, 0, "LaunchSpec");

    QQmlComponent specComp(&specEngine, QUrl::fromLocalFile(launchInfo.absoluteFilePath()));
    if (specComp.isError()) {
        for (const QQmlError &e : specComp.errors())
            qCritical() << e.toString();
        return 1;
    }
    QScopedPointer<QObject> specObj(specComp.create());
    LaunchSpec *spec = qobject_cast<LaunchSpec *>(specObj.get());
    if (!spec) {
        qCritical("Root of Launch.qml must be a LaunchSpec element");
        return 1;
    }

    // Phase 2 — create the transport-appropriate bus client
    AbstractBusClient *client =
        (spec->transport() == QLatin1String("tcp"))
            ? static_cast<AbstractBusClient *>(new BusClient(&app))
            : static_cast<AbstractBusClient *>(new StdioBusClient(&app));

    // attachTo fast-path: send inject to the target host and exit
    if (!spec->attachTo().isEmpty()) {
        const QString mainPath = QDir(launchDir).absoluteFilePath(spec->mainQml());
        const QString appName  = spec->name();
        const QString attachTo = spec->attachTo();
        const QString url      = QUrl::fromLocalFile(mainPath).toString();
        client->setName(appName + QStringLiteral("_launcher"));
        QObject::connect(client, &AbstractBusClient::connectedChanged, &app,
                         [client, attachTo, appName, url, &app]() {
                             if (client->isConnected()) {
                                 client->injectQml(attachTo, appName, url);
                                 QTimer::singleShot(500, &app, &QCoreApplication::quit);
                             }
                         });
        client->connectToBus();
        return app.exec();
    }

    client->setName(spec->name());

    // Standalone: stdio transport with no daemon pipe — skip bus connection entirely.
    // TCP transport always attempts to connect (server must be running).
    const bool standalone = (spec->transport() != QLatin1String("tcp")) && !stdinIsPipe();
    if (!standalone) {
        client->connectToBus();
        for (const QString &tag : spec->subscribes())
            client->subscribe(tag);
    }

    // Phase 3 — load Launch.qml in the real engine.
    // LaunchSpec::componentComplete() fires automatically and:
    //   • adds importPaths to the engine
    //   • loads mainQml
    //   • emits completed() (→ onCompleted: {} handler in Launch.qml)
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("busClient"), client);
    engine.load(QUrl::fromLocalFile(launchInfo.absoluteFilePath()));
    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
