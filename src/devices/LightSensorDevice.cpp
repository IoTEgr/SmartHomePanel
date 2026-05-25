#include "LightSensorDevice.h"
#include "../hardware/BoardPins.h"

LightSensorDevice::LightSensorDevice(const QString &id, const QString &name,
                                     int iioChannel, QObject *parent)
    : IDevice(id, name, QStringLiteral("light_sensor"), QStringLiteral("☀️"), parent)
{
    m_reader.setGpioLine(BoardPins::LIGHT_SENSOR_LINE);
    m_reader.setIioChannel(iioChannel);
    setAvailable(m_reader.isAvailable());
    setStatusText(m_reader.isAvailable()
                      ? QStringLiteral("GPIO%1 光敏 / IIO ch%2")
                            .arg(BoardPins::LIGHT_SENSOR_LINE)
                            .arg(iioChannel)
                      : QStringLiteral("光敏不可用"));

    m_timer = new QTimer(this);
    m_timer->setInterval(2000);
    connect(m_timer, &QTimer::timeout, this, &LightSensorDevice::poll);
    m_timer->start();
    poll();
}

void LightSensorDevice::poll()
{
    int lux = 0;
    if (!m_reader.readLuxEstimate(&lux)) {
        setAvailable(false);
        setStatusText(m_reader.lastError());
        return;
    }

    setAvailable(true);
    m_lux = lux;
    const bool dark = m_lux < 350;
    if (m_on != dark) {
        m_on = dark;
        emit stateChanged();
    }
    setStatusText(QStringLiteral("%1 lux").arg(m_lux));
    emit luxChanged();
}

void LightSensorDevice::refresh()
{
    poll();
}
