#include "DeviceFactory.h"
#include <functional>
#include "GpioRelayDevice.h"
#include "GpioLightDevice.h"
#include "LightSensorDevice.h"
#include "ServoWindowDevice.h"
#include "MqttAliyunDevice.h"
#include "../hardware/BoardPins.h"
#include "../services/MqttBridgeService.h"
#include "../core/AppContext.h"

DeviceFactory &DeviceFactory::instance()
{
    static DeviceFactory factory;
    return factory;
}

DeviceFactory::DeviceFactory(QObject *parent)
    : QObject(parent)
{
    m_creators.insert(QStringLiteral("relay"), [](const QJsonObject &c, QObject *p) {
        const unsigned line = static_cast<unsigned>(
            c.value(QStringLiteral("line")).toInt(BoardPins::RELAY_LINE));
        return new GpioRelayDevice(c.value(QStringLiteral("id")).toString(),
                                   c.value(QStringLiteral("name")).toString(), line, p);
    });
    m_creators.insert(QStringLiteral("light"), [](const QJsonObject &c, QObject *p) {
        const unsigned line = static_cast<unsigned>(
            c.value(QStringLiteral("line")).toInt(BoardPins::LIGHT_LINE));
        return new GpioLightDevice(c.value(QStringLiteral("id")).toString(),
                                   c.value(QStringLiteral("name")).toString(), line, p);
    });
    m_creators.insert(QStringLiteral("light_sensor"), [](const QJsonObject &c, QObject *p) {
        return new LightSensorDevice(c.value(QStringLiteral("id")).toString(),
                                     c.value(QStringLiteral("name")).toString(),
                                     c.value(QStringLiteral("adcChannel"))
                                         .toInt(BoardPins::LIGHT_ADC_CHANNEL),
                                     p);
    });
    m_creators.insert(QStringLiteral("window"), [](const QJsonObject &c, QObject *p) {
        const unsigned pwm = static_cast<unsigned>(
            c.value(QStringLiteral("pwmChannel")).toInt(BoardPins::SERVO_PWM_CHANNEL));
        return new ServoWindowDevice(c.value(QStringLiteral("id")).toString(),
                                     c.value(QStringLiteral("name")).toString(), pwm, p);
    });
    m_creators.insert(QStringLiteral("mqtt"), [](const QJsonObject &c, QObject *p) {
        return new MqttAliyunDevice(c.value(QStringLiteral("id")).toString(),
                                    c.value(QStringLiteral("name")).toString(),
                                    c.value(QStringLiteral("topic")).toString(),
                                    AppContext::instance().mqtt(), p);
    });
}

IDevice *DeviceFactory::create(const QJsonObject &config, QObject *parent)
{
    const QString type = config.value(QStringLiteral("type")).toString();
    auto it = m_creators.find(type);
    if (it == m_creators.end())
        return nullptr;
    return it.value()(config, parent);
}

QStringList DeviceFactory::supportedTypes() const
{
    return m_creators.keys();
}
