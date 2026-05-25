#ifndef GPIOLINE_H
#define GPIOLINE_H

#include <QString>

struct gpiod_chip;
struct gpiod_line;
struct gpiod_line_request;

/** libgpiod v2/v3 单线输入/输出（树莓派 libgpiod3） */
class GpioLine
{
public:
    GpioLine();
    ~GpioLine();

    void setChipPath(const QString &path);
    void setOffset(unsigned int offset);

    bool requestOutput(int initialValue = 0);
    bool requestInput();
    bool setValue(int value);
    int value() const;
    void release();

    bool isRequested() const;
    QString lastError() const { return m_lastError; }

private:
    bool requestDirection(bool output, int initialValue);

    QString m_chipPath;
    unsigned int m_offset = 0;
    gpiod_chip *m_chip = nullptr;
    gpiod_line_request *m_request = nullptr; // v2
    gpiod_line *m_line = nullptr;            // v1
    bool m_isOutput = false;
    QString m_lastError;
};

#endif
