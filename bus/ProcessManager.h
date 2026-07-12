#pragma once
#include <QObject>
#include <QHash>
#include <QString>
#include <QStringList>

class QProcess;
class BusConfig;
class IInProcessHost;

class ProcessManager : public QObject
{
    Q_OBJECT
public:
    explicit ProcessManager(QObject *parent = nullptr);
    ~ProcessManager();

    // configDir: base directory for resolving relative exe/workingDir paths.
    // Pass QFileInfo(configPath).absoluteDir().absolutePath() from the daemon.
    bool load(BusConfig *config, const QString &configDir = {});

    // Host for apps whose Launch.qml leaves both exe and attachTo empty — these
    // load directly inside the daemon (one QQmlEngine per app) instead of being
    // spawned as a QProcess. Not owned; must outlive this ProcessManager.
    void setInProcessHost(IInProcessHost *host) { m_inProcessHost = host; }

    // Direct C++ entry — useful for tests and manual setup (bypasses QML config)
    void addEntry(const QString &name, const QString &exe,
                  const QStringList &args = {},
                  const QString &workingDir = {},
                  const QStringList &subscribes = {},
                  const QString &transport = QStringLiteral("stdio"),
                  bool autoRestart = false,
                  int restartDelayMs = 1000,
                  int maxRestarts = 5);

    bool launch(const QString &name);
    void kill(const QString &name);
    void restart(const QString &name);

    bool isRunning(const QString &name) const;
    QProcess *processFor(const QString &name) const;
    QStringList names() const;
    QStringList autoLaunchNames() const;
    QStringList subscriptionsFor(const QString &name) const;
    QString transportFor(const QString &name) const;
    QString attachToFor(const QString &name) const;
    QString mainQmlUrlFor(const QString &name) const;

signals:
    void processStarted(const QString &name);
    void processStopped(const QString &name);
    void processCrashed(const QString &name);
    void processRestarted(const QString &name);

private:
    bool m_destroying = false;

    struct Entry {
        QString exe;
        QStringList args;
        QString workingDir;
        QStringList subscribes;
        QString transport;          // "stdio" or "tcp"
        QString attachTo;           // non-empty: inject into this running client instead of spawning
        QString mainQmlUrl;         // file URL to the app's main QML (for inject payload)
        bool autoLaunch  = false;
        bool autoRestart = false;
        int restartDelayMs = 1000;
        int maxRestarts = 5;

        // In-process apps: loaded via IInProcessHost instead of QProcess.
        bool inProcess = false;
        QString launchQmlPath;

        QProcess *process = nullptr;
        int restartCount = 0;
    };

    void onProcessFinished(const QString &name, int exitCode, int exitStatus);
    void scheduleRestart(const QString &name);

    QHash<QString, Entry> m_entries;
    QString m_configDir;
    IInProcessHost *m_inProcessHost = nullptr;
};
