#ifndef SETTINGSSERVICE_H
#define SETTINGSSERVICE_H

#include <QObject>
#include <QSettings>

class SettingsService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString wifiSsid READ wifiSsid WRITE setWifiSsid NOTIFY settingsChanged)
    Q_PROPERTY(QString wifiPassword READ wifiPassword WRITE setWifiPassword NOTIFY settingsChanged)
    Q_PROPERTY(QString weatherAppId READ weatherAppId WRITE setWeatherAppId NOTIFY settingsChanged)
    Q_PROPERTY(QString weatherSecret READ weatherSecret WRITE setWeatherSecret NOTIFY settingsChanged)
    Q_PROPERTY(QString weatherCity READ weatherCity WRITE setWeatherCity NOTIFY settingsChanged)
    Q_PROPERTY(QString otaManifestUrl READ otaManifestUrl WRITE setOtaManifestUrl NOTIFY settingsChanged)
    Q_PROPERTY(QString mqttHost READ mqttHost WRITE setMqttHost NOTIFY settingsChanged)
    Q_PROPERTY(QString mqttTopicPrefix READ mqttTopicPrefix WRITE setMqttTopicPrefix NOTIFY settingsChanged)
    Q_PROPERTY(QString mqttClientId READ mqttClientId WRITE setMqttClientId NOTIFY settingsChanged)
    Q_PROPERTY(QString mqttUsername READ mqttUsername WRITE setMqttUsername NOTIFY settingsChanged)
    Q_PROPERTY(QString mqttPassword READ mqttPassword WRITE setMqttPassword NOTIFY settingsChanged)
    Q_PROPERTY(int mqttPort READ mqttPort WRITE setMqttPort NOTIFY settingsChanged)

public:
    explicit SettingsService(QObject *parent = nullptr);

    QString wifiSsid() const;
    QString wifiPassword() const;
    QString weatherAppId() const;
    QString weatherSecret() const;
    QString weatherCity() const;
    QString otaManifestUrl() const;
    QString mqttHost() const;
    QString mqttTopicPrefix() const;
    QString mqttClientId() const;
    QString mqttUsername() const;
    QString mqttPassword() const;
    int mqttPort() const;

    void setWifiSsid(const QString &v);
    void setWifiPassword(const QString &v);
    void setWeatherAppId(const QString &v);
    void setWeatherSecret(const QString &v);
    void setWeatherCity(const QString &v);
    void setOtaManifestUrl(const QString &v);
    void setMqttHost(const QString &v);
    void setMqttTopicPrefix(const QString &v);
    void setMqttClientId(const QString &v);
    void setMqttUsername(const QString &v);
    void setMqttPassword(const QString &v);
    void setMqttPort(int v);

    Q_INVOKABLE void save();
    Q_INVOKABLE void applyNetwork();
    Q_INVOKABLE void applyMqtt();

signals:
    void settingsChanged();

private:
    void ensureDefaults();
    void load();
    QSettings m_settings;
};

#endif
