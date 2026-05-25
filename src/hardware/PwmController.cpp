#include "PwmController.h"
#include "BoardPins.h"
#include <QDir>
#include <QFile>

PwmController::PwmController()
    : m_chip(QString::fromUtf8(BoardPins::PWM_CHIP_NAME))
    , m_channel(BoardPins::SERVO_PWM_CHANNEL)
{}

void PwmController::setChip(const QString &chipName)
{
    m_chip = chipName;
    m_exported = false;
}

void PwmController::setChannel(unsigned int channel)
{
    m_channel = channel;
    m_exported = false;
}

QString PwmController::pwmPath() const
{
    return QStringLiteral("/sys/class/pwm/%1/pwm%2").arg(m_chip).arg(m_channel);
}

bool PwmController::writeSysfs(const QString &attr, const QString &value)
{
    QFile f(pwmPath() + QLatin1Char('/') + attr);
    if (!f.open(QIODevice::WriteOnly)) {
        m_lastError = QStringLiteral("写入 %1 失败").arg(attr);
        return false;
    }
    f.write(value.toUtf8());
    return true;
}

bool PwmController::ensureExported()
{
    if (m_exported && QDir(pwmPath()).exists())
        return true;

    const QString chipDir = QStringLiteral("/sys/class/pwm/%1").arg(m_chip);
    if (!QDir(chipDir).exists()) {
        m_lastError = QStringLiteral("未找到 %1，请在 /boot/firmware/config.txt 启用 dtoverlay=pwm").arg(m_chip);
        return false;
    }

    QFile exportFile(chipDir + QStringLiteral("/export"));
    if (exportFile.open(QIODevice::WriteOnly | QIODevice::Append)) {
        exportFile.write(QByteArray::number(m_channel));
        exportFile.close();
    }

    if (!QDir(pwmPath()).exists()) {
        m_lastError = QStringLiteral("PWM 通道 %1 导出失败").arg(m_channel);
        return false;
    }

    writeSysfs(QStringLiteral("period"), QString::number(BoardPins::PWM_PERIOD_NS));
    m_exported = true;
    return true;
}

bool PwmController::probe()
{
    return ensureExported();
}

bool PwmController::setEnabled(bool on)
{
    if (!ensureExported())
        return false;
    return writeSysfs(QStringLiteral("enable"), on ? QStringLiteral("1") : QStringLiteral("0"));
}

bool PwmController::setDutyPercent(int percent)
{
    if (!ensureExported())
        return false;
    percent = qBound(0, percent, 100);
    const unsigned int duty = BoardPins::PWM_DUTY_CLOSED_NS
        + static_cast<unsigned int>((BoardPins::PWM_DUTY_OPEN_NS - BoardPins::PWM_DUTY_CLOSED_NS)
                                    * percent / 100.0);
    return writeSysfs(QStringLiteral("duty_cycle"), QString::number(duty));
}

bool PwmController::setAngle(int degrees)
{
    degrees = qBound(0, degrees, 90);
    const int pct = degrees * 100 / 90;
    if (!setDutyPercent(pct))
        return false;
    return setEnabled(true);
}
