#include "GpioLine.h"
#include <gpiod.h>

GpioLine::GpioLine() = default;

bool GpioLine::isRequested() const
{
#if defined(SMARTHOME_GPIOD_V2)
    return m_request != nullptr;
#else
    return m_line != nullptr;
#endif
}

GpioLine::~GpioLine()
{
    release();
}

void GpioLine::setChipPath(const QString &path)
{
    if (isRequested())
        release();
    m_chipPath = path;
}

void GpioLine::setOffset(unsigned int offset)
{
    if (isRequested())
        release();
    m_offset = offset;
}

#if defined(SMARTHOME_GPIOD_V2)

bool GpioLine::requestDirection(bool output, int initialValue)
{
    release();

    m_chip = gpiod_chip_open(m_chipPath.toLocal8Bit().constData());
    if (!m_chip) {
        m_lastError = QStringLiteral("无法打开 %1").arg(m_chipPath);
        return false;
    }

    gpiod_line_settings *settings = gpiod_line_settings_new();
    if (!settings) {
        m_lastError = QStringLiteral("gpiod_line_settings_new 失败");
        gpiod_chip_close(m_chip);
        m_chip = nullptr;
        return false;
    }

    const auto dir = output ? GPIOD_LINE_DIRECTION_OUTPUT : GPIOD_LINE_DIRECTION_INPUT;
    gpiod_line_settings_set_direction(settings, dir);
    if (output) {
        const auto val = initialValue ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE;
        gpiod_line_settings_set_output_value(settings, val);
    }

    gpiod_line_config *lineCfg = gpiod_line_config_new();
    gpiod_line_config_add_line_settings(lineCfg, &m_offset, 1, settings);
    gpiod_line_settings_free(settings);

    gpiod_request_config *reqCfg = gpiod_request_config_new();
    gpiod_request_config_set_consumer(reqCfg, "SmartHomePanel");

    m_request = gpiod_chip_request_lines(m_chip, reqCfg, lineCfg);
    gpiod_request_config_free(reqCfg);
    gpiod_line_config_free(lineCfg);

    if (!m_request) {
        m_lastError = QStringLiteral("申请 GPIO line %1 失败").arg(m_offset);
        gpiod_chip_close(m_chip);
        m_chip = nullptr;
        return false;
    }

    m_isOutput = output;
    return true;
}

bool GpioLine::setValue(int v)
{
    if (!m_request || !m_isOutput) {
        m_lastError = QStringLiteral("线路未申请为输出");
        return false;
    }
    const auto val = v ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE;
    if (gpiod_line_request_set_value(m_request, m_offset, val) < 0) {
        m_lastError = QStringLiteral("写 GPIO 失败");
        return false;
    }
    return true;
}

int GpioLine::value() const
{
    if (!m_request)
        return -1;
    const int v = gpiod_line_request_get_value(m_request, m_offset);
    if (v < 0)
        return -1;
    return v == GPIOD_LINE_VALUE_ACTIVE ? 1 : 0;
}

void GpioLine::release()
{
    if (m_request) {
        gpiod_line_request_release(m_request);
        m_request = nullptr;
    }
    if (m_chip) {
        gpiod_chip_close(m_chip);
        m_chip = nullptr;
    }
    m_isOutput = false;
}

#else // libgpiod 1.x（仅编译用；树莓派请用 2.x）

bool GpioLine::requestDirection(bool output, int initialValue)
{
    release();

    auto *chip = gpiod_chip_open(m_chipPath.toLocal8Bit().constData());
    if (!chip) {
        m_lastError = QStringLiteral("无法打开 %1").arg(m_chipPath);
        return false;
    }

    auto *line = gpiod_chip_get_line(chip, m_offset);
    if (!line) {
        m_lastError = QStringLiteral("无效 line %1").arg(m_offset);
        gpiod_chip_close(chip);
        return false;
    }

    int rc = output
        ? gpiod_line_request_output(line, "SmartHomePanel", initialValue ? 1 : 0)
        : gpiod_line_request_input(line, "SmartHomePanel");
    if (rc < 0) {
        m_lastError = QStringLiteral("申请 GPIO line %1 失败").arg(m_offset);
        gpiod_chip_close(chip);
        return false;
    }

    m_chip = chip;
    m_line = line;
    m_isOutput = output;
    return true;
}

bool GpioLine::setValue(int v)
{
    if (!m_line || !m_isOutput)
        return false;
    return gpiod_line_set_value(m_line, v ? 1 : 0) >= 0;
}

int GpioLine::value() const
{
    if (!m_line)
        return -1;
    return gpiod_line_get_value(m_line);
}

void GpioLine::release()
{
    if (m_line) {
        gpiod_line_release(m_line);
        m_line = nullptr;
    }
    if (m_chip) {
        gpiod_chip_close(m_chip);
        m_chip = nullptr;
    }
    m_isOutput = false;
}

#endif

bool GpioLine::requestOutput(int initialValue)
{
    return requestDirection(true, initialValue);
}

bool GpioLine::requestInput()
{
    return requestDirection(false, 0);
}
