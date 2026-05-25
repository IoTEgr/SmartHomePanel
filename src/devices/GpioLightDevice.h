#ifndef GPIOLIGHTDEVICE_H
#define GPIOLIGHTDEVICE_H

#include "IDevice.h"
#include "../hardware/GpioLine.h"

/** 灯控 — libgpiod v2 数字输出 */
class GpioLightDevice : public IDevice
{
    Q_OBJECT
public:
    GpioLightDevice(const QString &id, const QString &name, unsigned int line,
                    QObject *parent = nullptr);

protected:
    void applyHardware(bool on) override;

private:
    GpioLine m_gpio;
    bool m_hwOk = false;
};

#endif
