#include "AbstractBusClient.h"

QJsonObject AbstractBusClient::makeRegisterCmd(const QString &name)
{
    return QJsonObject{{QStringLiteral("cmd"),  QStringLiteral("register")},
                        {QStringLiteral("name"), name}};
}

QJsonObject AbstractBusClient::makeSubscribeCmd(const QString &tag)
{
    return QJsonObject{{QStringLiteral("cmd"), QStringLiteral("subscribe")},
                        {QStringLiteral("tag"), tag}};
}

QJsonObject AbstractBusClient::makeUnsubscribeCmd(const QString &tag)
{
    return QJsonObject{{QStringLiteral("cmd"), QStringLiteral("unsubscribe")},
                        {QStringLiteral("tag"), tag}};
}

QJsonObject AbstractBusClient::makePublishCmd(const QString &to, const QJsonObject &data)
{
    return QJsonObject{{QStringLiteral("cmd"),  QStringLiteral("publish")},
                        {QStringLiteral("to"),   to},
                        {QStringLiteral("data"), data}};
}

QJsonObject AbstractBusClient::makeLaunchCmd(const QString &name)
{
    return QJsonObject{{QStringLiteral("cmd"),  QStringLiteral("launch")},
                        {QStringLiteral("name"), name}};
}

QJsonObject AbstractBusClient::makeInjectCmd(const QString &target, const QString &name,
                                              const QString &url, const QString &source)
{
    QJsonObject cmd;
    cmd[QStringLiteral("cmd")]    = QStringLiteral("inject");
    cmd[QStringLiteral("target")] = target;
    cmd[QStringLiteral("name")]   = name;
    if (!url.isEmpty())    cmd[QStringLiteral("url")]    = url;
    if (!source.isEmpty()) cmd[QStringLiteral("source")] = source;
    return cmd;
}

void AbstractBusClient::dispatchIncoming(const QJsonObject &msg)
{
    if (msg[QStringLiteral("push")].toBool()) {
        const QJsonObject data = msg[QStringLiteral("data")].toObject();
        if (data[QStringLiteral("inject")].toBool()) {
            emit injectionRequested(
                data[QStringLiteral("name")].toString(),
                data[QStringLiteral("url")].toString(),
                data[QStringLiteral("source")].toString());
            return;
        }
        emit messageReceived(
            msg[QStringLiteral("from")].toString(),
            msg[QStringLiteral("sender")].toString(),
            data);
        return;
    }
    if (msg.contains(QStringLiteral("event"))) {
        const QString event = msg[QStringLiteral("event")].toString();
        const QString name  = msg[QStringLiteral("name")].toString();
        if (event == QLatin1String("process_started"))
            emit launchReady(name);
        else if (event == QLatin1String("process_stopped") || event == QLatin1String("process_crashed"))
            emit launchError(name, event);
        // "launching" is informational — silently ignored
        return;
    }
    if (msg.contains(QStringLiteral("error"))) {
        const QString e = msg[QStringLiteral("error")].toString();
        if (e == QLatin1String("unknown_process") || e == QLatin1String("launch_failed"))
            emit launchError(msg[QStringLiteral("name")].toString(), e);
        else
            emit errorOccurred(e);
        return;
    }
    // {"ok":true} is the register acknowledgement
    if (msg[QStringLiteral("ok")].toBool() && !m_registered) {
        m_registered = true;
        emit connectedChanged();
    }
}
