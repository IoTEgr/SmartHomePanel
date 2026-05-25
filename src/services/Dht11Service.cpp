#include "Dht11Service.h"
#include "../hardware/Dht11Worker.h"
#include <QSettings>
#include <QMetaObject>
#include <QVariant>

QVariantList Dht11Service::tempHistory() const
{
    QVariantList list;
    for (double v : m_tempHistory)
        list.append(v);
    return list;
}

QVariantList Dht11Service::humidityHistory() const
{
    QVariantList list;
    for (double v : m_humidityHistory)
        list.append(v);
    return list;
}

Dht11Service::Dht11Service(QObject *parent)
    : QObject(parent)
{
    QSettings s(QStringLiteral("SmartHome"), QStringLiteral("Panel"));
    m_chipPath = s.value(QStringLiteral("dht11/chip"), m_chipPath).toString();
    m_lineOffset = s.value(QStringLiteral("dht11/line"), m_lineOffset).toInt();

    m_worker = new Dht11Worker();
    m_workerThread = new QThread(this);
    m_worker->moveToThread(m_workerThread);
    connect(m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(m_worker, &Dht11Worker::finished, this, &Dht11Service::onReading);

    m_workerThread->start();
    applyWorkerConfig();

    m_timer = new QTimer(this);
    m_timer->setInterval(2500);
    connect(m_timer, &QTimer::timeout, this, &Dht11Service::requestPoll);
    m_timer->start();

    m_historyTimer = new QTimer(this);
    m_historyTimer->setInterval(kHistoryIntervalMs);
    connect(m_historyTimer, &QTimer::timeout, this, [this] {
        m_tempHistory.append(m_temp);
        m_humidityHistory.append(m_humidity);
        while (m_tempHistory.size() > kHistoryMax)
            m_tempHistory.removeFirst();
        while (m_humidityHistory.size() > kHistoryMax)
            m_humidityHistory.removeFirst();
        emit historyChanged();
    });
    m_historyTimer->start();

    for (int i = 0; i < 48; ++i) {
        m_tempHistory.append(m_temp);
        m_humidityHistory.append(m_humidity);
    }
    emit historyChanged();

    QTimer::singleShot(200, this, &Dht11Service::requestPoll);
}

Dht11Service::~Dht11Service()
{
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait(3000);
    }
}

QString Dht11Service::statusText() const
{
    if (!m_available)
        return m_lastError.isEmpty() ? QStringLiteral("传感器离线") : m_lastError;
    return QStringLiteral("DHT11 GPIO%1").arg(m_lineOffset);
}

void Dht11Service::setChipPath(const QString &path)
{
    if (m_chipPath == path)
        return;
    m_chipPath = path;
    QSettings(QStringLiteral("SmartHome"), QStringLiteral("Panel"))
        .setValue(QStringLiteral("dht11/chip"), path);
    emit configChanged();
    applyWorkerConfig();
    requestPoll();
}

void Dht11Service::setLineOffset(int offset)
{
    if (m_lineOffset == offset)
        return;
    m_lineOffset = offset;
    QSettings(QStringLiteral("SmartHome"), QStringLiteral("Panel"))
        .setValue(QStringLiteral("dht11/line"), offset);
    emit configChanged();
    applyWorkerConfig();
    requestPoll();
}

void Dht11Service::applyWorkerConfig()
{
    if (!m_worker)
        return;
    QMetaObject::invokeMethod(
        m_worker, "setConfig", Qt::QueuedConnection,
        Q_ARG(QString, m_chipPath),
        Q_ARG(unsigned int, static_cast<unsigned int>(m_lineOffset)));
}

void Dht11Service::requestPoll()
{
    if (!m_worker)
        return;
    QMetaObject::invokeMethod(m_worker, "poll", Qt::QueuedConnection);
}

void Dht11Service::onReading(bool ok, double temp, double humidity, const QString &error)
{
    if (ok) {
        m_temp = temp;
        m_humidity = humidity;
        m_available = true;
        m_simulated = false;
        m_lastError.clear();
    } else {
        m_available = false;
        m_simulated = false;
        m_lastError = error;
    }
    emit readingChanged();
}
