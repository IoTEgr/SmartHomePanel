#include "Dht11Reader.h"

#include <QFile>
#include <gpiod.h>

#include <array>
#include <chrono>
#include <thread>

namespace {

using Clock = std::chrono::steady_clock;

void sleepUs(int us)
{
    std::this_thread::sleep_for(std::chrono::microseconds(us));
}

int64_t nowUs()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(
               Clock::now().time_since_epoch())
        .count();
}

#if defined(SMARTHOME_GPIOD_V2)

struct LineSession {
    gpiod_chip *chip = nullptr;
    gpiod_line_request *lineReq = nullptr;
    unsigned int offset = 0;

    ~LineSession() { release(); }

    void release()
    {
        if (lineReq) {
            gpiod_line_request_release(lineReq);
            lineReq = nullptr;
        }
        if (chip) {
            gpiod_chip_close(chip);
            chip = nullptr;
        }
    }

    bool request(const QString &chipPath, unsigned int off, bool output, int initialValue)
    {
        release();
        offset = off;
        chip = gpiod_chip_open(chipPath.toLocal8Bit().constData());
        if (!chip)
            return false;

        gpiod_line_settings *settings = gpiod_line_settings_new();
        if (!settings) {
            release();
            return false;
        }
        gpiod_line_settings_set_direction(
            settings, output ? GPIOD_LINE_DIRECTION_OUTPUT : GPIOD_LINE_DIRECTION_INPUT);
        if (output) {
            gpiod_line_settings_set_output_value(
                settings, initialValue ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE);
        }

        gpiod_line_config *lineCfg = gpiod_line_config_new();
        gpiod_line_config_add_line_settings(lineCfg, &offset, 1, settings);
        gpiod_line_settings_free(settings);

        gpiod_request_config *reqCfg = gpiod_request_config_new();
        gpiod_request_config_set_consumer(reqCfg, "dht11");

        lineReq = gpiod_chip_request_lines(chip, reqCfg, lineCfg);
        gpiod_request_config_free(reqCfg);
        gpiod_line_config_free(lineCfg);

        if (!lineReq) {
            release();
            return false;
        }
        return true;
    }

    bool setValue(int v) const
    {
        if (!lineReq)
            return false;
        return gpiod_line_request_set_value(
                   lineReq, offset, v ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE)
            >= 0;
    }

    int getValue() const
    {
        if (!lineReq)
            return -1;
        const int v = gpiod_line_request_get_value(lineReq, offset);
        if (v < 0)
            return -1;
        return v == GPIOD_LINE_VALUE_ACTIVE ? 1 : 0;
    }
};

#else // libgpiod 1.x

struct LineSession {
    gpiod_chip *chip = nullptr;
    gpiod_line *line = nullptr;

    ~LineSession() { release(); }

    void release()
    {
        if (line) {
            gpiod_line_release(line);
            line = nullptr;
        }
        if (chip) {
            gpiod_chip_close(chip);
            chip = nullptr;
        }
    }

    bool request(const QString &chipPath, unsigned int off, bool output, int initialValue)
    {
        release();
        chip = gpiod_chip_open(chipPath.toLocal8Bit().constData());
        if (!chip)
            return false;
        line = gpiod_chip_get_line(chip, off);
        if (!line) {
            release();
            return false;
        }
        const int rc = output
            ? gpiod_line_request_output(line, "dht11", initialValue ? 1 : 0)
            : gpiod_line_request_input(line, "dht11");
        if (rc < 0) {
            release();
            return false;
        }
        return true;
    }

    bool setValue(int v) const
    {
        return line && gpiod_line_set_value(line, v ? 1 : 0) >= 0;
    }

    int getValue() const
    {
        return line ? gpiod_line_get_value(line) : -1;
    }
};

#endif

} // namespace

Dht11Reader::Dht11Reader() = default;

Dht11Reader::Dht11Reader(const QString &chipPath, unsigned int lineOffset)
    : m_chipPath(chipPath)
    , m_lineOffset(lineOffset)
{}

void Dht11Reader::setChip(const QString &chipPath)
{
    m_chipPath = chipPath;
}

void Dht11Reader::setLineOffset(unsigned int offset)
{
    m_lineOffset = offset;
}

bool Dht11Reader::isHardwareAvailable() const
{
    return QFile::exists(m_chipPath);
}

bool Dht11Reader::read(double *temperatureC, double *humidityPct)
{
    if (!temperatureC || !humidityPct) {
        m_lastError = QStringLiteral("无效输出参数");
        return false;
    }
    if (!isHardwareAvailable()) {
        m_lastError = QStringLiteral("未找到 %1").arg(m_chipPath);
        return false;
    }

    for (int attempt = 0; attempt < 3; ++attempt) {
        if (readOnce(temperatureC, humidityPct))
            return true;
        sleepUs(1200000);
    }
    return false;
}

bool Dht11Reader::readOnce(double *temperatureC, double *humidityPct)
{
    LineSession out;
    if (!out.request(m_chipPath, m_lineOffset, true, 1)) {
        m_lastError = QStringLiteral("GPIO 输出请求失败");
        return false;
    }

    out.setValue(0);
    sleepUs(20000);
    out.setValue(1);
    sleepUs(40);
    out.release();

    LineSession in;
    if (!in.request(m_chipPath, m_lineOffset, false, 0)) {
        m_lastError = QStringLiteral("GPIO 输入请求失败");
        return false;
    }

    auto waitLevel = [&](int want, int timeoutUs) -> bool {
        const int64_t deadline = nowUs() + timeoutUs;
        while (nowUs() < deadline) {
            const int v = in.getValue();
            if (v < 0)
                return false;
            if (v == want)
                return true;
        }
        return false;
    };

    auto measureLevelUs = [&](int level, int timeoutUs) -> int {
        if (!waitLevel(level, timeoutUs))
            return -1;
        const int64_t start = nowUs();
        const int64_t deadline = start + timeoutUs;
        while (nowUs() < deadline) {
            const int v = in.getValue();
            if (v < 0)
                return -1;
            if (v != level)
                return static_cast<int>(nowUs() - start);
        }
        return -1;
    };

    if (!waitLevel(0, 100) || !waitLevel(1, 100) || !waitLevel(0, 100)) {
        m_lastError = QStringLiteral("DHT11 无响应");
        return false;
    }

    std::array<uint8_t, 5> data{};
    for (int i = 0; i < 40; ++i) {
        if (!waitLevel(1, 100)) {
            m_lastError = QStringLiteral("数据位超时");
            return false;
        }
        const int highUs = measureLevelUs(1, 120);
        if (highUs < 0) {
            m_lastError = QStringLiteral("数据位测量失败");
            return false;
        }
        const int byteIdx = i / 8;
        data[byteIdx] <<= 1;
        if (highUs > 40)
            data[byteIdx] |= 1;
    }

    const uint8_t checksum = static_cast<uint8_t>(data[0] + data[1] + data[2] + data[3]);
    if (checksum != data[4]) {
        m_lastError = QStringLiteral("校验失败");
        return false;
    }

    *humidityPct = static_cast<double>(data[0]) + static_cast<double>(data[1]) / 10.0;
    *temperatureC = static_cast<double>(data[2]) + static_cast<double>(data[3]) / 10.0;
    return true;
}
