#include "MqttAliyunDevice.h"
#include "../services/MqttBridgeService.h"

MqttAliyunDevice::MqttAliyunDevice(const QString &id, const QString &name,
                                   const QString &topic, MqttBridgeService *mqtt,
                                   QObject *parent)
    : IDevice(id, name, QStringLiteral("mqtt"), QStringLiteral("☁️"), parent)
    , m_topic(topic)
    , m_mqtt(mqtt)
{
    setStatusText(mqtt && mqtt->connected()
                    ? QStringLiteral("云端在线")
                    : QStringLiteral("未连接"));
}

void MqttAliyunDevice::applyHardware(bool on)
{
    if (m_mqtt)
        m_mqtt->publish(m_topic, on ? "1" : "0");
    setStatusText(on ? QStringLiteral("已开启 (MQTT)") : QStringLiteral("已关闭 (MQTT)"));
}
