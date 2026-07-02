#include "LaunchSpec.h"
#include <QFileInfo>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>

LaunchSpec::LaunchSpec(QObject *parent) : QObject(parent) {}

void LaunchSpec::setName(const QString &v)
{
    if (m_name == v) return;
    m_name = v;
    emit nameChanged();
}

void LaunchSpec::setTransport(const QString &v)
{
    if (m_transport == v) return;
    m_transport = v;
    emit transportChanged();
}

void LaunchSpec::setSubscribes(const QStringList &v)
{
    m_subscribes = v;
    emit subscribesChanged();
}

void LaunchSpec::setImportPaths(const QStringList &v)
{
    m_importPaths = v;
    emit importPathsChanged();
}

void LaunchSpec::setMainQml(const QString &v)
{
    if (m_mainQml == v) return;
    m_mainQml = v;
    emit mainQmlChanged();
}

void LaunchSpec::setAttachTo(const QString &v)
{
    if (m_attachTo == v) return;
    m_attachTo = v;
    emit attachToChanged();
}

void LaunchSpec::componentComplete()
{
    QQmlEngine *engine = qmlEngine(this);
    if (!engine) {
        emit completed();
        return;
    }

    // Resolve paths relative to the Launch.qml file's directory.
    QQmlContext *ctx = QQmlEngine::contextForObject(this);
    const QString dir = ctx
        ? QFileInfo(ctx->baseUrl().toLocalFile()).absoluteDir().absolutePath()
        : QString();

    for (const QString &p : m_importPaths)
        engine->addImportPath(QDir(dir).absoluteFilePath(p));

    // attachTo apps don't load mainQml themselves — they inject into another client.
    // Defer the load to the next event loop iteration: calling appEngine->load()
    // from inside componentComplete() is a nested load on the same engine, which
    // prevents Qt from resolving its own QML module import paths correctly.
    if (m_attachTo.isEmpty() && !m_mainQml.isEmpty()) {
        auto *appEngine = qobject_cast<QQmlApplicationEngine *>(engine);
        if (appEngine) {
            const QUrl url = QUrl::fromLocalFile(QDir(dir).absoluteFilePath(m_mainQml));
            QTimer::singleShot(0, appEngine, [appEngine, url, this]() {
                appEngine->load(url);
                emit completed();
            });
            return;
        }
    }

    emit completed();
}
