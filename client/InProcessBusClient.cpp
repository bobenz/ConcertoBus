#include "InProcessBusClient.h"
#include "InProcessTransport.h"

#include <QJsonDocument>

InProcessBusClient::InProcessBusClient(InProcessTransport *transport, QObject *parent)
    : AbstractBusClient(parent)
    , m_transport(transport)
{
}

void InProcessBusClient::setName(const QString &name)
{
    if (m_name == name) return;
    m_name = name;
    emit nameChanged();
}

void InProcessBusClient::connectToBus()
{
    if (!m_name.isEmpty())
        sendJson(makeRegisterCmd(m_name));
}

void InProcessBusClient::subscribe(const QString &tag)
{
    sendJson(makeSubscribeCmd(tag));
}

void InProcessBusClient::unsubscribe(const QString &tag)
{
    sendJson(makeUnsubscribeCmd(tag));
}

void InProcessBusClient::publish(const QString &to, const QJsonObject &data)
{
    sendJson(makePublishCmd(to, data));
}

void InProcessBusClient::launch(const QString &name)
{
    sendJson(makeLaunchCmd(name));
}

void InProcessBusClient::injectQml(const QString &target, const QString &name,
                                    const QString &url, const QString &source)
{
    sendJson(makeInjectCmd(target, name, url, source));
}

void InProcessBusClient::sendJson(const QJsonObject &obj)
{
    m_transport->receiveFromClient(this, QJsonDocument(obj).toJson(QJsonDocument::Compact));
}

void InProcessBusClient::deliver(const QByteArray &json)
{
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) return;

    dispatchIncoming(doc.object());
}
