#include "IDevice.h"

IDevice::IDevice(const QString &id, const QString &name,
                 const QString &type, const QString &icon,
                 QObject *parent)
    : QObject(parent)
    , m_id(id)
    , m_name(name)
    , m_type(type)
    , m_icon(icon)
{}

void IDevice::setOn(bool value)
{
    if (m_on == value)
        return;
    m_on = value;
    applyHardware(m_on);
    emit stateChanged();
}

void IDevice::toggle()
{
    setOn(!m_on);
}

void IDevice::setAvailable(bool v)
{
    if (m_available == v)
        return;
    m_available = v;
    emit stateChanged();
}

void IDevice::setStatusText(const QString &text)
{
    if (m_statusText == text)
        return;
    m_statusText = text;
    emit stateChanged();
}
