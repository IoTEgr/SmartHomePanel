#ifndef DHT11READER_H
#define DHT11READER_H

#include <QString>

/**
 * DHT11 单总线读取 — libgpiod v2/v3
 * 默认 BCM4 (line 4, 物理 Pin 7)
 */
class Dht11Reader
{
public:
    Dht11Reader();
    Dht11Reader(const QString &chipPath, unsigned int lineOffset);

    void setChip(const QString &chipPath);
    void setLineOffset(unsigned int offset);

    bool read(double *temperatureC, double *humidityPct);
    bool isHardwareAvailable() const;
    QString lastError() const { return m_lastError; }

private:
    bool readOnce(double *temperatureC, double *humidityPct);

    QString m_chipPath = QStringLiteral("/dev/gpiochip0");
    unsigned int m_lineOffset = 4;
    QString m_lastError;
};

#endif
