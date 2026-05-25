#ifndef CPUMONITORSERVICE_H
#define CPUMONITORSERVICE_H

#include <QObject>
#include <QTimer>

class CpuMonitorService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double loadPercent READ loadPercent NOTIFY loadChanged)
    Q_PROPERTY(QString loadText READ loadText NOTIFY loadChanged)

public:
    explicit CpuMonitorService(QObject *parent = nullptr);
    double loadPercent() const { return m_load; }
    QString loadText() const;

signals:
    void loadChanged();

private:
    void poll();
    double readCpuLoad();

    QTimer *m_timer = nullptr;
    double m_load = 0;
    qint64 m_prevIdle = 0;
    qint64 m_prevTotal = 0;
};

#endif
