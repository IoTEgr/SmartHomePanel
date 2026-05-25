#ifndef MQTTALIYUNDEVICE_H
#define MQTTALIYUNDEVICE_H

#include "IDevice.h"

class MqttBridgeService;

class MqttAliyunDevice : public IDevice
{
    Q_OBJECT
public:
    MqttAliyunDevice(const QString &id, const QString &name,
                     const QString &topic, MqttBridgeService *mqtt,
                     QObject *parent = nullptr);

protected:
    void applyHardware(bool on) override;

private:
    QString m_topic;
    MqttBridgeService *m_mqtt = nullptr;
};

#endif
