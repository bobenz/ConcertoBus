#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QDir>
#include <QFileInfo>
#include <QTimer>
#include <QUrl>
#include <QtQml>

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

    QQmlApplicationEngine engine;
    qmlRegisterType<LaunchSpec>("ConcertoBus", 1, 0, "LaunchSpec");

    // Load Launch.qml via QQmlComponent so LaunchSpec::componentComplete()
    // fires on the real engine (adding launchDir + importPaths to it)
    // without making the spec a root object.
    QQmlComponent specComp(&engine, QUrl::fromLocalFile(launchInfo.absoluteFilePath()));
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

    // attachTo fast-path: send inject to target host and exit.
    if (!spec->attachTo().isEmpty()) {
        const QString mainPath = QDir(launchDir).absoluteFilePath(spec->mainQml());
        const QString appName  = spec->name();
        const QString attachTo = spec->attachTo();
        const QString url      = QUrl::fromLocalFile(mainPath).toString();
        AbstractBusClient *client =
            (spec->transport() == QLatin1String("tcp"))
                ? static_cast<AbstractBusClient *>(new BusClient(&app))
                : static_cast<AbstractBusClient *>(new StdioBusClient(&app));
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

    AbstractBusClient *client =
        (spec->transport() == QLatin1String("tcp"))
            ? static_cast<AbstractBusClient *>(new BusClient(&app))
            : static_cast<AbstractBusClient *>(new StdioBusClient(&app));
    client->setName(spec->name());

    // Connect to the bus only when pm.exe launched this process.
    const bool managedByDaemon = qEnvironmentVariableIsSet("CONCERTO_BUS_MANAGED");
    if (managedByDaemon) {
        client->connectToBus();
        for (const QString &tag : spec->subscribes())
            client->subscribe(tag);
    }

    engine.rootContext()->setContextProperty(QStringLiteral("busClient"), client);

    const QString mainPath = QDir(launchDir).absoluteFilePath(spec->mainQml());
    engine.load(QUrl::fromLocalFile(mainPath));
    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
