#ifndef LIGHTLEVELREADER_H
#define LIGHTLEVELREADER_H

#include <QString>
#include "GpioLine.h"

/** 树莓派光敏：优先 IIO（扩展 ADC），否则 GPIO 数字输入估算照度 */
class LightLevelReader
{
public:
    LightLevelReader();

    void setGpioLine(unsigned int lineOffset);
    void setIioChannel(int channel);

    bool readLuxEstimate(int *lux) const;
    QString lastError() const { return m_lastError; }
    bool isAvailable() const;

private:
    bool readIioRaw(int *raw) const;
    QString iioRawPath() const;

    GpioLine m_gpio;
    int m_iioChannel = 0;
    mutable QString m_lastError;
};

#endif
