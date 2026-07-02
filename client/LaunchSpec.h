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
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString transport READ transport WRITE setTransport NOTIFY transportChanged)
    Q_PROPERTY(QStringList subscribes READ subscribes WRITE setSubscribes NOTIFY subscribesChanged)
    Q_PROPERTY(QStringList importPaths READ importPaths WRITE setImportPaths NOTIFY importPathsChanged)
    Q_PROPERTY(QString mainQml READ mainQml WRITE setMainQml NOTIFY mainQmlChanged)
    Q_PROPERTY(QString attachTo READ attachTo WRITE setAttachTo NOTIFY attachToChanged)

public:
    explicit LaunchSpec(QObject *parent = nullptr);

    QString name() const { return m_name; }
    void setName(const QString &v);

    QString transport() const { return m_transport; }
    void setTransport(const QString &v);

    QStringList subscribes() const { return m_subscribes; }
    void setSubscribes(const QStringList &v);

    QStringList importPaths() const { return m_importPaths; }
    void setImportPaths(const QStringList &v);

    QString mainQml() const { return m_mainQml; }
    void setMainQml(const QString &v);

    QString attachTo() const { return m_attachTo; }
    void setAttachTo(const QString &v);

    // QQmlParserStatus
    void classBegin() override {}
    void componentComplete() override;

signals:
    void nameChanged();
    void transportChanged();
    void subscribesChanged();
    void importPathsChanged();
    void mainQmlChanged();
    void attachToChanged();
    void completed();   // emitted from componentComplete(); maps to onCompleted: {} in QML

private:
    QString     m_name;
    QString     m_transport  = QStringLiteral("stdio");
    QStringList m_subscribes;
    QStringList m_importPaths;
    QString     m_mainQml    = QStringLiteral("App.qml");
    QString     m_attachTo;
};
