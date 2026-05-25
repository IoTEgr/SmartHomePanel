#include "CpuMonitorService.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <cstdlib>

CpuMonitorService::CpuMonitorService(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(3000);
    connect(m_timer, &QTimer::timeout, this, &CpuMonitorService::poll);
    m_timer->start();
    poll();
}

QString CpuMonitorService::loadText() const
{
    return QString::number(m_load, 'f', 1) + QStringLiteral("%");
}

void CpuMonitorService::poll()
{
    const double v = readCpuLoad();
    if (qAbs(v - m_load) > 0.05) {
        m_load = v;
        emit loadChanged();
    }
}

double CpuMonitorService::readCpuLoad()
{
    QFile f(QStringLiteral("/proc/stat"));
    if (!f.open(QIODevice::ReadOnly))
        return m_load;

    QTextStream in(&f);
    QString line = in.readLine();
    if (!line.startsWith(QStringLiteral("cpu ")))
        return m_load;

    const QStringList parts = line.split(QRegularExpression(QStringLiteral("\\s+")),
                                         Qt::SkipEmptyParts);
    if (parts.size() < 5)
        return m_load;

    qint64 user = parts[1].toLongLong();
    qint64 nice = parts[2].toLongLong();
    qint64 system = parts[3].toLongLong();
    qint64 idle = parts[4].toLongLong();
    const qint64 total = user + nice + system + idle;
    const qint64 totalIdle = idle;

    if (m_prevTotal == 0) {
        m_prevTotal = total;
        m_prevIdle = totalIdle;
        return 0;
    }

    const qint64 dTotal = total - m_prevTotal;
    const qint64 dIdle = totalIdle - m_prevIdle;
    m_prevTotal = total;
    m_prevIdle = totalIdle;

    if (dTotal <= 0)
        return m_load;
    return qBound(0.0, 100.0 * (1.0 - static_cast<double>(dIdle) / dTotal), 100.0);
}
