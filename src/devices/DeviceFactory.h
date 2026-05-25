#ifndef DEVICEFACTORY_H
#define DEVICEFACTORY_H

#include <QObject>
#include <QJsonObject>
#include <QHash>

class IDevice;

/**
 * @brief 设备工厂 — 根据类型创建 GPIO / PWM / MQTT 等设备实例
 */
class DeviceFactory : public QObject
{
    Q_OBJECT
public:
    static DeviceFactory &instance();

    IDevice *create(const QJsonObject &config, QObject *parent = nullptr);
    QStringList supportedTypes() const;

private:
    explicit DeviceFactory(QObject *parent = nullptr);
    using Creator = std::function<IDevice *(const QJsonObject &, QObject *)>;
    QHash<QString, Creator> m_creators;
};

#endif // DEVICEFACTORY_H
