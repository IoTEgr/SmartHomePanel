#ifndef DHT11WORKER_H
#define DHT11WORKER_H

#include <QObject>
#include <memory>
#include "Dht11Reader.h"

class Dht11Worker : public QObject
{
    Q_OBJECT
public:
    explicit Dht11Worker(QObject *parent = nullptr);
    ~Dht11Worker() override = default;

public slots:
    void setConfig(const QString &chipPath, unsigned int lineOffset);
    void poll();

signals:
    void finished(bool ok, double temp, double humidity, const QString &error);

private:
    std::unique_ptr<Dht11Reader> m_reader;
};

#endif
