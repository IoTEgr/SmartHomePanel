#ifndef LIGHTSENSORDEVICE_H
#define LIGHTSENSORDEVICE_H

#include "IDevice.h"
#include "../hardware/LightLevelReader.h"
#include <QTimer>

class LightSensorDevice : public IDevice
{
    Q_OBJECT
    Q_PROPERTY(int lux READ lux NOTIFY luxChanged)

public:
    LightSensorDevice(const QString &id, const QString &name, int iioChannel, QObject *parent = nullptr);

    int lux() const { return m_lux; }

    void refresh() override;

signals:
    void luxChanged();

protected:
    void applyHardware(bool on) override { Q_UNUSED(on); }

private:
    void poll();

    LightLevelReader m_reader;
    QTimer *m_timer = nullptr;
    int m_lux = 0;
};

#endif
