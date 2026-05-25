#include "GpioLightDevice.h"
#include "../hardware/BoardPins.h"

GpioLightDevice::GpioLightDevice(const QString &id, const QString &name,
                                 unsigned int line, QObject *parent)
    : IDevice(id, name, QStringLiteral("light"), QStringLiteral("💡"), parent)
{
    m_gpio.setChipPath(QString::fromUtf8(BoardPins::GPIO_CHIP));
    m_gpio.setOffset(line);
    m_hwOk = m_gpio.requestOutput(0);
    setAvailable(m_hwOk);
    setStatusText(m_hwOk ? QStringLiteral("PC11 灯控就绪") : m_gpio.lastError());
}

void GpioLightDevice::applyHardware(bool on)
{
    if (!m_hwOk) {
        setStatusText(m_gpio.lastError());
        return;
    }
    m_gpio.setValue(on ? 1 : 0);
    setStatusText(on ? QStringLiteral("灯已开") : QStringLiteral("灯已关"));
}
