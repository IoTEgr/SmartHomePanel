#ifndef APPCONTEXT_H
#define APPCONTEXT_H

#include <QObject>
#include <QQmlEngine>

class NtpService;
class CpuMonitorService;
class WeatherService;
class Dht11Service;
class MusicPlayerService;
class CameraService;
class DeviceManagerService;
class SceneService;
class SettingsService;
class OtaUpdateService;
class LogService;
class AiAssistantService;
class MqttBridgeService;
class AutomationEngine;
class WifiService;

class AppContext : public QObject
{
    Q_OBJECT
public:
    static AppContext &instance();

    void initialize(QQmlEngine *engine);
    void registerQmlTypes();
    void shutdown();

    NtpService *ntp() const { return m_ntp; }
    CpuMonitorService *cpu() const { return m_cpu; }
    WeatherService *weather() const { return m_weather; }
    Dht11Service *climate() const { return m_climate; }
    MusicPlayerService *music() const { return m_music; }
    CameraService *cameras() const { return m_cameras; }
    DeviceManagerService *devices() const { return m_devices; }
    SceneService *scenes() const { return m_scenes; }
    SettingsService *settings() const { return m_settings; }
    WifiService *wifi() const { return m_wifi; }
    OtaUpdateService *ota() const { return m_ota; }
    LogService *logs() const { return m_logs; }
    AiAssistantService *ai() const { return m_ai; }
    MqttBridgeService *mqtt() const { return m_mqtt; }
    AutomationEngine *automation() const { return m_automation; }

private:
    explicit AppContext(QObject *parent = nullptr);
    ~AppContext() override;

    NtpService *m_ntp = nullptr;
    CpuMonitorService *m_cpu = nullptr;
    WeatherService *m_weather = nullptr;
    Dht11Service *m_climate = nullptr;
    MusicPlayerService *m_music = nullptr;
    CameraService *m_cameras = nullptr;
    DeviceManagerService *m_devices = nullptr;
    SceneService *m_scenes = nullptr;
    SettingsService *m_settings = nullptr;
    WifiService *m_wifi = nullptr;
    OtaUpdateService *m_ota = nullptr;
    LogService *m_logs = nullptr;
    AiAssistantService *m_ai = nullptr;
    MqttBridgeService *m_mqtt = nullptr;
    AutomationEngine *m_automation = nullptr;
};

#endif
