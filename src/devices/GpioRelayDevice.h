#ifndef GPIORELAYDEVICE_H
#define GPIORELAYDEVICE_H

#include "IDevice.h"
#include "../hardware/GpioLine.h"

class GpioRelayDevice : public IDevice
{
    Q_OBJECT
    Q_PROPERTY(unsigned int line READ line CONSTANT)
public:
    GpioRelayDevice(const QString &id, const QString &name, unsigned int line,
                    QObject *parent = nullptr);
    unsigned int line() const { return m_line; }
    void refresh() override;

protected:
    void applyHardware(bool on) override;

private:
    unsigned int m_line;
    GpioLine m_gpio;
    bool m_hwOk = false;
};

#endif
