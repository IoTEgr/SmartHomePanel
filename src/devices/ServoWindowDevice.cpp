#include "ServoWindowDevice.h"
#include "../hardware/BoardPins.h"

ServoWindowDevice::ServoWindowDevice(const QString &id, const QString &name,
                                   unsigned int pwmChannel, QObject *parent)
    : IDevice(id, name, QStringLiteral("window"), QStringLiteral("🪟"), parent)
    , m_pwmChannel(pwmChannel)
{
    m_pwm.setChannel(m_pwmChannel);
    m_hwOk = m_pwm.probe();
    setAvailable(m_hwOk);
    setStatusText(m_hwOk
                      ? QStringLiteral("GPIO18 PWM 舵机")
                      : m_pwm.lastError());
    applyHardware(false);
}

void ServoWindowDevice::applyHardware(bool on)
{
    m_angle = on ? 90 : 0;
    if (!m_hwOk) {
        setStatusText(m_pwm.lastError());
        emit angleChanged();
        return;
    }
    if (!m_pwm.setAngle(m_angle)) {
        setStatusText(m_pwm.lastError());
    } else {
        setStatusText(on ? QStringLiteral("开窗 %1°").arg(m_angle)
                         : QStringLiteral("关窗"));
    }
    emit angleChanged();
}
