#include "GpioRelayDevice.h"
#include "../hardware/BoardPins.h"

GpioRelayDevice::GpioRelayDevice(const QString &id, const QString &name,
                                 unsigned int line, QObject *parent)
    : IDevice(id, name, QStringLiteral("relay"), QStringLiteral("⚡"), parent)
    , m_line(line)
{
    m_gpio.setChipPath(QString::fromUtf8(BoardPins::GPIO_CHIP));
    m_gpio.setOffset(m_line);
    m_hwOk = m_gpio.requestOutput(0);
    setAvailable(m_hwOk);
    setStatusText(m_hwOk ? QStringLiteral("PC6 继电器就绪") : m_gpio.lastError());
}

void GpioRelayDevice::applyHardware(bool on)
{
    if (!m_hwOk) {
        setStatusText(m_gpio.lastError());
        return;
    }
    m_gpio.setValue(on ? 1 : 0);
    setStatusText(on ? QStringLiteral("已吸合") : QStringLiteral("已断开"));
}

void GpioRelayDevice::refresh()
{
    setAvailable(m_hwOk);
}
