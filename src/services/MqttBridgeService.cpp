#include "MqttBridgeService.h"
#include <QDebug>

MqttBridgeService::MqttBridgeService(QObject *parent)
    : QObject(parent)
{
#ifdef HAVE_QT_MQTT
    setupClient();
#endif
}

MqttBridgeService::~MqttBridgeService() = default;

bool MqttBridgeService::connected() const
{
#ifdef HAVE_QT_MQTT
    return m_client && m_client->state() == QMqttClient::Connected;
#else
    return m_connected;
#endif
}

void MqttBridgeService::configureAliyun(const QString &host, quint16 port,
                                        const QString &clientId, const QString &username,
                                        const QString &password, const QString &topicPrefix)
{
    m_host = host;
    m_port = port;
    m_clientId = clientId;
    m_username = username;
    m_password = password;
    m_prefix = topicPrefix;
    connectBroker();
}

void MqttBridgeService::configure(const QString &host, const QString &topicPrefix)
{
    configureAliyun(host, 1883, {}, {}, {}, topicPrefix);
}

#ifdef HAVE_QT_MQTT
void MqttBridgeService::setupClient()
{
    m_client = new QMqttClient(this);
    connect(m_client, &QMqttClient::stateChanged, this, [this](QMqttClient::ClientState s) {
        m_connected = (s == QMqttClient::Connected);
        switch (s) {
        case QMqttClient::Disconnected:
            m_statusText = QStringLiteral("已断开");
            break;
        case QMqttClient::Connecting:
            m_statusText = QStringLiteral("连接中...");
            break;
        case QMqttClient::Connected:
            m_statusText = QStringLiteral("阿里云 IoT 已连接");
            qDebug() << "[MQTT] connected to" << m_host;
            break;
        }
        emit connectionChanged();
    });
    connect(m_client, &QMqttClient::errorChanged, this, [this](QMqttClient::ClientError err) {
        if (err != QMqttClient::NoError) {
            m_statusText = QStringLiteral("MQTT 错误 #%1").arg(static_cast<int>(err));
            qWarning() << "[MQTT]" << m_statusText;
            emit connectionChanged();
        }
    });
    connect(m_client, &QMqttClient::messageReceived, this,
            [this](const QByteArray &msg, const QMqttTopicName &topic) {
                emit messageReceived(topic.name(), QString::fromUtf8(msg));
            });
}
#endif

void MqttBridgeService::connectBroker()
{
    if (m_host.isEmpty()) {
        m_statusText = QStringLiteral("未配置 MQTT 主机");
        emit connectionChanged();
        return;
    }

#ifdef HAVE_QT_MQTT
    if (!m_client)
        setupClient();
    m_client->setHostname(m_host);
    m_client->setPort(m_port);
    m_client->setClientId(m_clientId);
    m_client->setUsername(m_username);
    m_client->setPassword(m_password);
    m_client->setKeepAlive(60);
    m_client->setProtocolVersion(QMqttClient::MQTT_3_1_1);
    m_client->connectToHost();
#else
    m_connected = false;
    m_statusText = QStringLiteral("未编译 Qt MQTT 模块");
    qWarning() << m_statusText;
    emit connectionChanged();
#endif
}

void MqttBridgeService::disconnectBroker()
{
#ifdef HAVE_QT_MQTT
    if (m_client)
        m_client->disconnectFromHost();
#endif
}

void MqttBridgeService::publish(const QString &topic, const QString &payload, quint8 qos)
{
    QString full = topic;
    if (!topic.startsWith(QLatin1Char('/')))
        full = m_prefix + (m_prefix.endsWith(QLatin1Char('/')) ? QString() : QStringLiteral("/")) + topic;

#ifdef HAVE_QT_MQTT
    if (!m_client || m_client->state() != QMqttClient::Connected) {
        qWarning() << "[MQTT] publish while disconnected" << full;
        return;
    }
    m_client->publish(full, payload.toUtf8(), qos);
#else
    Q_UNUSED(qos)
    qDebug() << "[MQTT] stub publish" << full << payload;
#endif
}

void MqttBridgeService::subscribeTopic(const QString &topic, quint8 qos)
{
    QString full = topic;
    if (!topic.startsWith(QLatin1Char('/')))
        full = m_prefix + (m_prefix.endsWith(QLatin1Char('/')) ? QString() : QStringLiteral("/")) + topic;

#ifdef HAVE_QT_MQTT
    if (m_client && m_client->state() == QMqttClient::Connected)
        m_client->subscribe(full, qos);
#else
    Q_UNUSED(qos)
    Q_UNUSED(full)
#endif
}
