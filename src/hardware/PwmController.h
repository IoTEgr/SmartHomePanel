#ifndef PWMCONTROLLER_H
#define PWMCONTROLLER_H

#include <QString>

/** 树莓派 sysfs PWM（GPIO18 / pwmchip0 channel 0）舵机 */
class PwmController
{
public:
    PwmController();

    void setChip(const QString &chipName);
    void setChannel(unsigned int channel);

    bool setAngle(int degrees);
    bool setDutyPercent(int percent);
    bool setEnabled(bool on);
    bool probe();

    QString lastError() const { return m_lastError; }

private:
    bool ensureExported();
    bool writeSysfs(const QString &attr, const QString &value);
    QString pwmPath() const;

    QString m_chip;
    unsigned int m_channel = 0;
    bool m_exported = false;
    QString m_lastError;
};

#endif
