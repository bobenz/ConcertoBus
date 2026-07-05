#pragma once
#include <QObject>
#include <QStringList>

// Daemon-side reader for an app's Launch.qml.
// Reads process-management fields (exe, args, autoRestart, …) that client.exe ignores,
// plus the shared fields (name, transport, subscribes, attachTo).
// Client-only fields (importPaths, mainQml) are accepted and stored but never used.
// Registered as "LaunchSpec" under "ConcertoBus 1.0" so the same Launch.qml
// is parseable by both the daemon and client.exe.
class LaunchSpecReader : public QObject
{
    Q_OBJECT
    // Shared fields
    Q_PROPERTY(QString name      READ name      WRITE setName      NOTIFY nameChanged)
    Q_PROPERTY(QString transport READ transport WRITE setTransport NOTIFY transportChanged)
    Q_PROPERTY(QStringList subscribes READ subscribes WRITE setSubscribes NOTIFY subscribesChanged)
    Q_PROPERTY(QString attachTo  READ attachTo  WRITE setAttachTo  NOTIFY attachToChanged)
    // Daemon fields
    Q_PROPERTY(QString exe         READ exe         WRITE setExe         NOTIFY exeChanged)
    Q_PROPERTY(QStringList args    READ args        WRITE setArgs        NOTIFY argsChanged)
    Q_PROPERTY(QString workingDir  READ workingDir  WRITE setWorkingDir  NOTIFY workingDirChanged)
    Q_PROPERTY(bool autoRestart    READ autoRestart WRITE setAutoRestart NOTIFY autoRestartChanged)
    Q_PROPERTY(int restartDelay    READ restartDelay WRITE setRestartDelay NOTIFY restartDelayChanged)
    Q_PROPERTY(int maxRestarts     READ maxRestarts  WRITE setMaxRestarts  NOTIFY maxRestartsChanged)
    // Client-only fields: accepted so Launch.qml parses without errors, otherwise ignored.
    Q_PROPERTY(QStringList importPaths READ importPaths WRITE setImportPaths NOTIFY importPathsChanged)
    Q_PROPERTY(QString mainQml READ mainQml WRITE setMainQml NOTIFY mainQmlChanged)
public:
    explicit LaunchSpecReader(QObject *parent = nullptr) : QObject(parent) {}

    QString     name()        const { return m_name; }
    QString     transport()   const { return m_transport; }
    QStringList subscribes()  const { return m_subscribes; }
    QString     attachTo()    const { return m_attachTo; }
    QString     exe()         const { return m_exe; }
    QStringList args()        const { return m_args; }
    QString     workingDir()  const { return m_workingDir; }
    bool        autoRestart() const { return m_autoRestart; }
    int         restartDelay() const { return m_restartDelay; }
    int         maxRestarts() const { return m_maxRestarts; }
    QStringList importPaths() const { return m_importPaths; }
    QString     mainQml()     const { return m_mainQml; }

    void setName(const QString &v)           { if (m_name != v)          { m_name = v;          emit nameChanged(); } }
    void setTransport(const QString &v)      { if (m_transport != v)     { m_transport = v;      emit transportChanged(); } }
    void setSubscribes(const QStringList &v) { m_subscribes = v;         emit subscribesChanged(); }
    void setAttachTo(const QString &v)       { if (m_attachTo != v)      { m_attachTo = v;       emit attachToChanged(); } }
    void setExe(const QString &v)            { if (m_exe != v)           { m_exe = v;            emit exeChanged(); } }
    void setArgs(const QStringList &v)       { m_args = v;               emit argsChanged(); }
    void setWorkingDir(const QString &v)     { if (m_workingDir != v)    { m_workingDir = v;     emit workingDirChanged(); } }
    void setAutoRestart(bool v)              { if (m_autoRestart != v)   { m_autoRestart = v;    emit autoRestartChanged(); } }
    void setRestartDelay(int v)              { if (m_restartDelay != v)  { m_restartDelay = v;   emit restartDelayChanged(); } }
    void setMaxRestarts(int v)               { if (m_maxRestarts != v)   { m_maxRestarts = v;    emit maxRestartsChanged(); } }
    void setImportPaths(const QStringList &v){ m_importPaths = v;        emit importPathsChanged(); }
    void setMainQml(const QString &v)        { if (m_mainQml != v)       { m_mainQml = v;        emit mainQmlChanged(); } }

signals:
    void nameChanged();
    void transportChanged();
    void subscribesChanged();
    void attachToChanged();
    void exeChanged();
    void argsChanged();
    void workingDirChanged();
    void autoRestartChanged();
    void restartDelayChanged();
    void maxRestartsChanged();
    void importPathsChanged();
    void mainQmlChanged();
    void completed();   // matches onCompleted: {} in Launch.qml; ignored by daemon

private:
    QString     m_name;
    QString     m_transport   = QStringLiteral("stdio");
    QStringList m_subscribes;
    QString     m_attachTo;
    QString     m_exe;
    QStringList m_args;
    QString     m_workingDir;
    bool        m_autoRestart  = false;
    int         m_restartDelay = 1000;
    int         m_maxRestarts  = 5;
    QStringList m_importPaths;
    QString     m_mainQml      = QStringLiteral("App.qml");
};
