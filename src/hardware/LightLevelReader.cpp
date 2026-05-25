#include "LightLevelReader.h"
#include "BoardPins.h"
#include <QFile>
#include <QtGlobal>

LightLevelReader::LightLevelReader()
{
    m_gpio.setChipPath(QString::fromUtf8(BoardPins::GPIO_CHIP));
    m_gpio.setOffset(BoardPins::LIGHT_SENSOR_LINE);
}

void LightLevelReader::setGpioLine(unsigned int lineOffset)
{
    m_gpio.setOffset(lineOffset);
}

void LightLevelReader::setIioChannel(int channel)
{
    m_iioChannel = channel;
}

QString LightLevelReader::iioRawPath() const
{
    return QStringLiteral("/sys/bus/iio/devices/iio:device0/in_voltage%1_raw")
        .arg(m_iioChannel);
}

bool LightLevelReader::isAvailable() const
{
    if (QFile::exists(iioRawPath()))
        return true;
    return QFile::exists(QString::fromUtf8(BoardPins::GPIO_CHIP));
}

bool LightLevelReader::readIioRaw(int *raw) const
{
    const QString path = iioRawPath();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        m_lastError = QStringLiteral("无法读取 %1").arg(path);
        return false;
    }
    *raw = f.readAll().trimmed().toInt();
    return true;
}

bool LightLevelReader::readLuxEstimate(int *lux) const
{
    if (!lux)
        return false;

    int raw = 0;
    if (readIioRaw(&raw)) {
        // 3.3V ADC，数值越大通常越亮（视分压而定，可按实际校准）
        *lux = qBound(0, raw * 2, 2000);
        return true;
    }

    GpioLine gpio;
    gpio.setChipPath(QString::fromUtf8(BoardPins::GPIO_CHIP));
    gpio.setOffset(BoardPins::LIGHT_SENSOR_LINE);
    if (!gpio.requestInput()) {
        m_lastError = gpio.lastError();
        return false;
    }
    const int v = gpio.value();
    // 数字光敏模块：低电平=亮 或 高电平=亮，常见模块低=有光
    *lux = (v == 0) ? 850 : 120;
    return true;
}
