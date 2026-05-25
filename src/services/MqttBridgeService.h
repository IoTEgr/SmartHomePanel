#ifndef MQTTBRIDGESERVICE_H
#define MQTTBRIDGESERVICE_H

#include <QObject>

#ifdef HAVE_QT_MQTT
#include <QtMqtt/qmqttclient.h>
#endif

/**
 * @brief 阿里云 IoT MQTT 桥接（Qt MQTT）
 */
class MqttBridgeService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectionChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY connectionChanged)

public:
    explicit MqttBridgeService(QObject *parent = nullptr);
    ~MqttBridgeService() override;

    bool connected() const;
    QString statusText() const { return m_statusText; }

    void configureAliyun(const QString &host, quint16 port,
                         const QString &clientId, const QString &username,
                         const QString &password, const QString &topicPrefix);

    /** @deprecated 兼容旧接口 */
    void configure(const QString &host, const QString &topicPrefix);

    Q_INVOKABLE void publish(const QString &topic, const QString &payload, quint8 qos = 0);
    Q_INVOKABLE void subscribeTopic(const QString &topic, quint8 qos = 0);
    Q_INVOKABLE void connectBroker();
    Q_INVOKABLE void disconnectBroker();

signals:
    void connectionChanged();
    void messageReceived(const QString &topic, const QString &payload);

private:
#ifdef HAVE_QT_MQTT
    void setupClient();
    QMqttClient *m_client = nullptr;
#endif
    QString m_host;
    quint16 m_port = 1883;
    QString m_clientId;
    QString m_username;
    QString m_password;
    QString m_prefix = QStringLiteral("/smarthome/device");
    QString m_statusText = QStringLiteral("未连接");
    bool m_connected = false;
};

#endif
