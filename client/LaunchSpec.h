#pragma once
#include <QObject>
#include <QDir>
#include <QStringList>
#include <QQmlEngine>
#include <QQmlParserStatus>
#include <QtQml/qqml.h>

// Self-describing application descriptor, loaded from Launch.qml.
// The daemon reads it to discover the process; ConcertoBusHost reads it
// to configure the bus client.
//
// Implements QQmlParserStatus: componentComplete() automatically adds
// importPaths to the engine and loads mainQml when not using attachTo.
class LaunchSpec : public QObject, public QQmlParserStatus
{
    Q_OBJECT
    Q_INTERFACES(QQmlParserStatus)
    QML_ELEMENT
    // Shared fields
    Q_PROPERTY(QString name      READ name      WRITE setName      NOTIFY nameChanged)
    Q_PROPERTY(QString transport READ transport WRITE setTransport NOTIFY transportChanged)
    Q_PROPERTY(QStringList subscribes READ subscribes WRITE setSubscribes NOTIFY subscribesChanged)
    Q_PROPERTY(QString attachTo  READ attachTo  WRITE setAttachTo  NOTIFY attachToChanged)
    // Client fields
    Q_PROPERTY(QStringList importPaths READ importPaths WRITE setImportPaths NOTIFY importPathsChanged)
    Q_PROPERTY(QString mainQml READ mainQml WRITE setMainQml NOTIFY mainQmlChanged)
    // Daemon-only fields: accepted so client.exe can load any Launch.qml without errors.
    Q_PROPERTY(QString exe        READ exe        WRITE setExe        NOTIFY exeChanged)
    Q_PROPERTY(QStringList args   READ args       WRITE setArgs       NOTIFY argsChanged)
    Q_PROPERTY(QString workingDir READ workingDir WRITE setWorkingDir NOTIFY workingDirChanged)
    Q_PROPERTY(bool autoRestart   READ autoRestart  WRITE setAutoRestart  NOTIFY autoRestartChanged)
    Q_PROPERTY(int restartDelay   READ restartDelay WRITE setRestartDelay NOTIFY restartDelayChanged)
    Q_PROPERTY(int maxRestarts    READ maxRestarts  WRITE setMaxRestarts  NOTIFY maxRestartsChanged)

public:
    explicit LaunchSpec(QObject *parent = nullptr);

    QString name() const { return m_name; }
    void setName(const QString &v);

    QString transport() const { return m_transport; }
    void setTransport(const QString &v);

    QStringList subscribes() const { return m_subscribes; }
    void setSubscribes(const QStringList &v);

    QString attachTo() const { return m_attachTo; }
    void setAttachTo(const QString &v);

    QStringList importPaths() const { return m_importPaths; }
    void setImportPaths(const QStringList &v);

    QString mainQml() const { return m_mainQml; }
    void setMainQml(const QString &v);

    // Daemon-only — stored so QML binding succeeds; client never uses these values.
    QString     exe()         const { return m_exe; }
    QStringList args()        const { return m_args; }
    QString     workingDir()  const { return m_workingDir; }
    bool        autoRestart() const { return m_autoRestart; }
    int         restartDelay() const { return m_restartDelay; }
    int         maxRestarts() const { return m_maxRestarts; }
    void setExe(const QString &v)            { m_exe = v;          emit exeChanged(); }
    void setArgs(const QStringList &v)       { m_args = v;         emit argsChanged(); }
    void setWorkingDir(const QString &v)     { m_workingDir = v;   emit workingDirChanged(); }
    void setAutoRestart(bool v)              { m_autoRestart = v;  emit autoRestartChanged(); }
    void setRestartDelay(int v)              { m_restartDelay = v; emit restartDelayChanged(); }
    void setMaxRestarts(int v)               { m_maxRestarts = v;  emit maxRestartsChanged(); }

    // QQmlParserStatus
    void classBegin() override {}
    void componentComplete() override;

signals:
    void nameChanged();
    void transportChanged();
    void subscribesChanged();
    void attachToChanged();
    void importPathsChanged();
    void mainQmlChanged();
    void exeChanged();
    void argsChanged();
    void workingDirChanged();
    void autoRestartChanged();
    void restartDelayChanged();
    void maxRestartsChanged();
    void completed();   // emitted from componentComplete(); maps to onCompleted: {} in QML

private:
    QString     m_name;
    QString     m_transport   = QStringLiteral("stdio");
    QStringList m_subscribes;
    QString     m_attachTo;
    QStringList m_importPaths;
    QString     m_mainQml     = QStringLiteral("App.qml");
    QString     m_exe;
    QStringList m_args;
    QString     m_workingDir;
    bool        m_autoRestart  = false;
    int         m_restartDelay = 1000;
    int         m_maxRestarts  = 5;
};
