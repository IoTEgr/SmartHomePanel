#include "AppContext.h"
#include "ServiceDiagnostics.h"
#include "../services/NtpService.h"
#include "../services/CpuMonitorService.h"
#include "../services/WeatherService.h"
#include "../services/Dht11Service.h"
#include "../services/MusicPlayerService.h"
#include "../services/CameraService.h"
#include "../services/DeviceManagerService.h"
#include "../services/SceneService.h"
#include "../services/SettingsService.h"
#include "../services/OtaUpdateService.h"
#include "../services/LogService.h"
#include "../services/AiAssistantService.h"
#include "../services/MqttBridgeService.h"
#include "../services/AutomationEngine.h"
#include "../services/WifiService.h"
#include <QQmlEngine>
#include <QtQml/qqml.h>
#include <QTimer>

AppContext &AppContext::instance()
{
    static AppContext ctx;
    return ctx;
}

AppContext::AppContext(QObject *parent)
    : QObject(parent)
{}

AppContext::~AppContext() = default;

void AppContext::initialize(QQmlEngine *engine)
{
    Q_UNUSED(engine);
    m_settings = new SettingsService(this);
    m_wifi = new WifiService(this);
    m_ntp = new NtpService(this);
    m_cpu = new CpuMonitorService(this);
    m_weather = new WeatherService(this);
    m_climate = new Dht11Service(this);
    m_music = new MusicPlayerService(this);
    m_cameras = new CameraService(this);
    m_mqtt = new MqttBridgeService(this);
    m_devices = new DeviceManagerService(this);
    m_automation = new AutomationEngine(this);
    m_scenes = new SceneService(this);
    m_ota = new OtaUpdateService(this);
    m_logs = new LogService(this);
    m_ai = new AiAssistantService(this);

    m_weather->setApiCredentials(m_settings->weatherAppId(), m_settings->weatherSecret());
    m_weather->setCity(m_settings->weatherCity());
    installQtLogSink();
    wireServiceDiagnostics(*this);

    QTimer::singleShot(2000, this, [this]() { m_settings->applyMqtt(); });
}

void AppContext::shutdown()
{
}

void AppContext::registerQmlTypes()
{
    auto &ctx = instance();
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "NtpService", ctx.ntp());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "CpuService", ctx.cpu());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "WeatherService", ctx.weather());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "ClimateService", ctx.climate());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "MusicService", ctx.music());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "CameraService", ctx.cameras());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "DeviceService", ctx.devices());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "SceneService", ctx.scenes());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "SettingsService", ctx.settings());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "WifiService", ctx.wifi());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "OtaService", ctx.ota());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "LogService", ctx.logs());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "AiService", ctx.ai());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "MqttService", ctx.mqtt());
    qmlRegisterSingletonInstance("SmartHomePanel", 1, 0, "AutomationService", ctx.automation());
}
