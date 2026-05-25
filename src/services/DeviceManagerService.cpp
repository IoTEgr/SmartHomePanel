#include "DeviceManagerService.h"
#include "../devices/DeviceFactory.h"
#include "../devices/IDevice.h"
#include "../hardware/BoardPins.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>

DeviceManagerService::DeviceManagerService(QObject *parent)
    : QAbstractListModel(parent)
{
    reloadFromConfig();
}

DeviceManagerService::~DeviceManagerService()
{
    qDeleteAll(m_devices);
}

int DeviceManagerService::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_devices.size();
}

QVariant DeviceManagerService::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_devices.size())
        return {};
    if (role == DeviceRole)
        return QVariant::fromValue(m_devices.at(index.row()));
    return {};
}

QHash<int, QByteArray> DeviceManagerService::roleNames() const
{
    return {{DeviceRole, "device"}};
}

QObject *DeviceManagerService::deviceAt(int index) const
{
    if (index < 0 || index >= m_devices.size())
        return nullptr;
    return m_devices.at(index);
}

void DeviceManagerService::toggleDevice(int index)
{
    if (auto *d = qobject_cast<IDevice *>(deviceAt(index)))
        d->toggle();
}

void DeviceManagerService::reloadFromConfig()
{
    const QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                         + QStringLiteral("/devices.json");
    QFile f(path);
    QJsonArray arr;
    if (f.open(QIODevice::ReadOnly))
        arr = QJsonDocument::fromJson(f.readAll()).array();

    beginResetModel();
    qDeleteAll(m_devices);
    m_devices.clear();

    if (arr.isEmpty()) {
        endResetModel();
        loadDefaults();
        emit countChanged();
        return;
    }

    for (const QJsonValue &v : arr) {
        if (auto *dev = DeviceFactory::instance().create(v.toObject(), this))
            m_devices.append(dev);
    }
    endResetModel();
    emit countChanged();
}

void DeviceManagerService::loadDefaults()
{
    const QJsonArray defaults = {
        QJsonObject{{QStringLiteral("type"), QStringLiteral("relay")},
                    {QStringLiteral("id"), QStringLiteral("relay1")},
                    {QStringLiteral("name"), QStringLiteral("客厅插座")},
                    {QStringLiteral("line"), static_cast<int>(BoardPins::RELAY_LINE)}},
        QJsonObject{{QStringLiteral("type"), QStringLiteral("light")},
                    {QStringLiteral("id"), QStringLiteral("light1")},
                    {QStringLiteral("name"), QStringLiteral("卧室灯")},
                    {QStringLiteral("line"), static_cast<int>(BoardPins::LIGHT_LINE)}},
        QJsonObject{{QStringLiteral("type"), QStringLiteral("light_sensor")},
                    {QStringLiteral("id"), QStringLiteral("ls1")},
                    {QStringLiteral("name"), QStringLiteral("玄关光敏 GPIO22")},
                    {QStringLiteral("adcChannel"), 0}},
        QJsonObject{{QStringLiteral("type"), QStringLiteral("window")},
                    {QStringLiteral("id"), QStringLiteral("win1")},
                    {QStringLiteral("name"), QStringLiteral("阳台窗户")},
                    {QStringLiteral("pwmChannel"), static_cast<int>(BoardPins::SERVO_PWM_CHANNEL)}},
        QJsonObject{{QStringLiteral("type"), QStringLiteral("mqtt")},
                    {QStringLiteral("id"), QStringLiteral("mqtt_fan")},
                    {QStringLiteral("name"), QStringLiteral("阿里云风扇")},
                    {QStringLiteral("topic"), QStringLiteral("fan")}}
    };

    beginResetModel();
    for (const QJsonValue &v : defaults) {
        if (auto *dev = DeviceFactory::instance().create(v.toObject(), this))
            m_devices.append(dev);
    }
    endResetModel();
    emit countChanged();
}
