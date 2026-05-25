#include "ServiceDiagnostics.h"
#include "AppContext.h"
#include "../services/LogService.h"
#include "../services/SettingsService.h"
#include <QObject>
#include "../services/WeatherService.h"
#include "../services/MusicPlayerService.h"
#include "../services/Dht11Service.h"
#include "../services/NtpService.h"
#include "../services/MqttBridgeService.h"
#include "../services/WifiService.h"
#include "../services/CameraService.h"

static QtMessageHandler s_prevHandler = nullptr;

static void qtLogSink(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    if (s_prevHandler)
        s_prevHandler(type, context, msg);

    LogService *log = AppContext::instance().logs();
    if (!log)
        return;

    const QString line = msg;
    switch (type) {
    case QtWarningMsg:
        log->warn(line);
        break;
    case QtCriticalMsg:
    case QtFatalMsg:
        log->error(line);
        break;
    default:
        break;
    }
}

void installQtLogSink()
{
    if (!s_prevHandler) {
        s_prevHandler = qInstallMessageHandler(qtLogSink);
    }
}

void wireServiceDiagnostics(AppContext &ctx)
{
    LogService *log = ctx.logs();
    if (!log)
        return;

    QObject *hub = &ctx;

    log->info(QStringLiteral("系统: 面板进程已启动"));

    log->info(QStringLiteral("设置: 已加载 (天气城市 %1)").arg(ctx.settings()->weatherCity()));

    QObject::connect(ctx.ntp(), &NtpService::syncStatusChanged, hub, [&ctx, log]() {
        if (ctx.ntp()->synced())
            log->info(QStringLiteral("NTP: 同步成功 %1 %2")
                          .arg(ctx.ntp()->currentDate(), ctx.ntp()->currentTime()));
    });
    QObject::connect(ctx.ntp(), &NtpService::syncError, hub, [log](const QString &err) {
        log->error(QStringLiteral("NTP: %1").arg(err));
    });
    log->info(QStringLiteral("NTP: 服务已启动"));

    log->info(QStringLiteral("CPU: 监控已启动"));

    QObject::connect(ctx.weather(), &WeatherService::fetchError, hub, [log](const QString &err) {
        log->error(QStringLiteral("天气: %1").arg(err));
    });
    QObject::connect(ctx.weather(), &WeatherService::weatherUpdated, hub, [&ctx, log]() {
        static bool s_weatherLogged;
        if (s_weatherLogged)
            return;
        if (ctx.weather()->ready()) {
            log->info(QStringLiteral("天气: 成功 — %1 %2° %3")
                          .arg(ctx.weather()->city(), ctx.weather()->temperature(),
                               ctx.weather()->condition()));
            s_weatherLogged = true;
        } else {
            log->warn(QStringLiteral("天气: 无数据"));
        }
    });
    log->info(QStringLiteral("天气: 界面就绪后后台加载"));

    QObject::connect(ctx.climate(), &Dht11Service::readingChanged, hub, [&ctx, log]() {
        static bool s_logged;
        if (s_logged)
            return;
        if (ctx.climate()->available()) {
            log->info(QStringLiteral("温湿度: 成功 — %1°C %2%")
                          .arg(ctx.climate()->temperature()).arg(ctx.climate()->humidity()));
            s_logged = true;
        }
    });
    QObject::connect(ctx.climate(), &Dht11Service::readingChanged, hub, [&ctx, log]() {
        static int s_failCount = 0;
        if (ctx.climate()->available() || s_failCount > 3)
            return;
        if (++s_failCount >= 4)
            log->warn(QStringLiteral("温湿度: %1").arg(ctx.climate()->statusText()));
    });
    log->info(QStringLiteral("温湿度: 服务已启动"));

    if (auto *music = ctx.music()) {
        QObject::connect(music, &MusicPlayerService::statusChanged, hub, [music, log]() {
            const QString st = music->status();
            if (st.contains(QStringLiteral("失败")) || st.contains(QStringLiteral("Jamendo:"))
                || st.contains(QStringLiteral("未获取")) || st.contains(QStringLiteral("重试")))
                log->warn(QStringLiteral("音乐: %1").arg(st));
            else if (st.contains(QStringLiteral("已加载")))
                log->info(QStringLiteral("音乐: %1").arg(st));
        });
        QObject::connect(music, &MusicPlayerService::nowPlaying, hub, [music, log]() {
            log->info(QStringLiteral("音乐: 正在播放 — %1").arg(music->title()));
        });
        QObject::connect(music, &MusicPlayerService::trackChanged, hub, [music, log]() {
            if (!music->playing())
                log->info(QStringLiteral("音乐: 已切换 — %1").arg(music->title()));
        });
        log->info(QStringLiteral("音乐: 界面就绪后后台加载"));
    }

    const int camCount = ctx.cameras()->rowCount();
    log->info(QStringLiteral("摄像头: %1 路（进入监控页拉流）").arg(camCount));
    for (int i = 0; i < camCount; ++i) {
        const QString url = ctx.cameras()->rtspUrlAt(i);
        log->info(QStringLiteral("摄像头[%1]: %2").arg(i).arg(url));
    }

    QObject::connect(ctx.mqtt(), &MqttBridgeService::connectionChanged, hub, [&ctx, log]() {
        if (ctx.mqtt()->connected())
            log->info(QStringLiteral("MQTT: 已连接"));
        else
            log->warn(QStringLiteral("MQTT: 未连接"));
    });

    log->info(QStringLiteral("设备/场景/自动化: 已就绪"));
}
