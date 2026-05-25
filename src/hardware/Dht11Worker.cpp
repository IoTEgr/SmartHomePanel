#include "Dht11Worker.h"
#include "Dht11Reader.h"

Dht11Worker::Dht11Worker(QObject *parent)
    : QObject(parent)
{}

void Dht11Worker::setConfig(const QString &chipPath, unsigned int lineOffset)
{
    m_reader = std::make_unique<Dht11Reader>(chipPath, lineOffset);
}

void Dht11Worker::poll()
{
    if (!m_reader) {
        emit finished(false, 0, 0, QStringLiteral("DHT11 未初始化"));
        return;
    }
    double t = 0;
    double h = 0;
    const bool ok = m_reader->read(&t, &h);
    emit finished(ok, t, h, m_reader->lastError());
}
