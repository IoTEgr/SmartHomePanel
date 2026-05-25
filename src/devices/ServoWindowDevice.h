#ifndef SERVOWINDOWDEVICE_H
#define SERVOWINDOWDEVICE_H

#include "IDevice.h"
#include "../hardware/PwmController.h"

class ServoWindowDevice : public IDevice
{
    Q_OBJECT
    Q_PROPERTY(int angle READ angle NOTIFY angleChanged)
    Q_PROPERTY(unsigned int pwmChannel READ pwmChannel CONSTANT)
public:
    ServoWindowDevice(const QString &id, const QString &name, unsigned int pwmChannel,
                      QObject *parent = nullptr);
    int angle() const { return m_angle; }
    unsigned int pwmChannel() const { return m_pwmChannel; }

signals:
    void angleChanged();

protected:
    void applyHardware(bool on) override;

private:
    PwmController m_pwm;
    unsigned int m_pwmChannel;
    int m_angle = 0;
    bool m_hwOk = false;
};

#endif
