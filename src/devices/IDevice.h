#ifndef IDEVICE_H
#define IDEVICE_H

#include <QObject>
#include <QString>

/**
 * @brief 可控设备抽象接口
 */
class IDevice : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString name READ name CONSTANT)
    Q_PROPERTY(QString type READ type CONSTANT)
    Q_PROPERTY(QString icon READ icon CONSTANT)
    Q_PROPERTY(bool on READ on WRITE setOn NOTIFY stateChanged)
    Q_PROPERTY(bool available READ available NOTIFY stateChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY stateChanged)

public:
    explicit IDevice(const QString &id, const QString &name,
                     const QString &type, const QString &icon,
                     QObject *parent = nullptr);

    QString id() const { return m_id; }
    QString name() const { return m_name; }
    QString type() const { return m_type; }
    QString icon() const { return m_icon; }
    bool on() const { return m_on; }
    bool available() const { return m_available; }
    QString statusText() const { return m_statusText; }

    virtual void setOn(bool value);
    Q_INVOKABLE virtual void toggle();
    virtual void refresh() {}

signals:
    void stateChanged();

protected:
    virtual void applyHardware(bool on) = 0;
    void setAvailable(bool v);
    void setStatusText(const QString &text);

    QString m_id;
    QString m_name;
    QString m_type;
    QString m_icon;
    bool m_on = false;
    bool m_available = true;
    QString m_statusText;
};

#endif // IDEVICE_H
