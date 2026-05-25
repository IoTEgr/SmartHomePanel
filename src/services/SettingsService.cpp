#include "SettingsService.h"
#include "../core/AppContext.h"
#include "WeatherService.h"
#include "MqttBridgeService.h"
#include <QProcess>

SettingsService::SettingsService(QObject *parent)
    : QObject(parent)
    , m_settings(QStringLiteral("SmartHome"), QStringLiteral("Panel"))
{
    ensureDefaults();
    load();
}

void SettingsService::ensureDefaults()
{
    if (!m_settings.contains(QStringLiteral("weather/appId"))) {
        m_settings.setValue(QStringLiteral("weather/appId"), QStringLiteral("88396944"));
        m_settings.setValue(QStringLiteral("weather/secret"), QStringLiteral("t2U7kzfd"));
        m_settings.setValue(QStringLiteral("weather/city"), QStringLiteral("深圳"));
    }
    if (!m_settings.contains(QStringLiteral("mqtt/host")))
        m_settings.setValue(QStringLiteral("mqtt/host"), QString());
    if (!m_settings.contains(QStringLiteral("mqtt/port")))
        m_settings.setValue(QStringLiteral("mqtt/port"), 1883);
    const QString city = m_settings.value(QStringLiteral("weather/city")).toString();
    if (city.isEmpty() || city == QStringLiteral("北京")
        || city.contains(QStringLiteral("宝安")))
        m_settings.setValue(QStringLiteral("weather/city"), QStringLiteral("深圳"));
    m_settings.sync();
}

QString SettingsService::wifiSsid() const { return m_settings.value(QStringLiteral("wifi/ssid")).toString(); }
QString SettingsService::wifiPassword() const { return m_settings.value(QStringLiteral("wifi/password")).toString(); }
QString SettingsService::weatherAppId() const { return m_settings.value(QStringLiteral("weather/appId")).toString(); }
QString SettingsService::weatherSecret() const { return m_settings.value(QStringLiteral("weather/secret")).toString(); }
QString SettingsService::weatherCity() const {
    return m_settings.value(QStringLiteral("weather/city"), QStringLiteral("深圳")).toString();
}
QString SettingsService::otaManifestUrl() const {
    return m_settings.value(QStringLiteral("ota/manifestUrl"),
        QStringLiteral("https://raw.githubusercontent.com/YOUR_USER/SmartHomePanel/main/deploy/manifest.json")).toString();
}
QString SettingsService::mqttHost() const { return m_settings.value(QStringLiteral("mqtt/host")).toString(); }
QString SettingsService::mqttTopicPrefix() const { return m_settings.value(QStringLiteral("mqtt/prefix")).toString(); }
QString SettingsService::mqttClientId() const { return m_settings.value(QStringLiteral("mqtt/clientId")).toString(); }
QString SettingsService::mqttUsername() const { return m_settings.value(QStringLiteral("mqtt/username")).toString(); }
QString SettingsService::mqttPassword() const { return m_settings.value(QStringLiteral("mqtt/password")).toString(); }
int SettingsService::mqttPort() const { return m_settings.value(QStringLiteral("mqtt/port"), 1883).toInt(); }

void SettingsService::setWifiSsid(const QString &v) { m_settings.setValue(QStringLiteral("wifi/ssid"), v); emit settingsChanged(); }
void SettingsService::setWifiPassword(const QString &v) { m_settings.setValue(QStringLiteral("wifi/password"), v); emit settingsChanged(); }
void SettingsService::setWeatherAppId(const QString &v) { m_settings.setValue(QStringLiteral("weather/appId"), v); emit settingsChanged(); }
void SettingsService::setWeatherSecret(const QString &v) { m_settings.setValue(QStringLiteral("weather/secret"), v); emit settingsChanged(); }
void SettingsService::setWeatherCity(const QString &v) { m_settings.setValue(QStringLiteral("weather/city"), v); emit settingsChanged(); }
void SettingsService::setOtaManifestUrl(const QString &v) { m_settings.setValue(QStringLiteral("ota/manifestUrl"), v); emit settingsChanged(); }
void SettingsService::setMqttHost(const QString &v) { m_settings.setValue(QStringLiteral("mqtt/host"), v); emit settingsChanged(); }
void SettingsService::setMqttTopicPrefix(const QString &v) { m_settings.setValue(QStringLiteral("mqtt/prefix"), v); emit settingsChanged(); }
void SettingsService::setMqttClientId(const QString &v) { m_settings.setValue(QStringLiteral("mqtt/clientId"), v); emit settingsChanged(); }
void SettingsService::setMqttPassword(const QString &v) { m_settings.setValue(QStringLiteral("mqtt/password"), v); emit settingsChanged(); }
void SettingsService::setMqttUsername(const QString &v) { m_settings.setValue(QStringLiteral("mqtt/username"), v); emit settingsChanged(); }
void SettingsService::setMqttPort(int v) { m_settings.setValue(QStringLiteral("mqtt/port"), v); emit settingsChanged(); }

void SettingsService::save()
{
    m_settings.sync();
    auto &ctx = AppContext::instance();
    ctx.weather()->setApiCredentials(weatherAppId(), weatherSecret());
    ctx.weather()->setCity(weatherCity());
    ctx.weather()->refresh();
    applyMqtt();
}

void SettingsService::applyMqtt()
{
    AppContext::instance().mqtt()->configureAliyun(
        mqttHost(),
        static_cast<quint16>(mqttPort()),
        mqttClientId(),
        mqttUsername(),
        mqttPassword(),
        mqttTopicPrefix());
}

void SettingsService::applyNetwork()
{
    QProcess::execute(QStringLiteral("nmcli"),
                      {QStringLiteral("dev"), QStringLiteral("wifi"),
                       QStringLiteral("connect"), wifiSsid(),
                       QStringLiteral("password"), wifiPassword()});
}

void SettingsService::load()
{
    emit settingsChanged();
}
