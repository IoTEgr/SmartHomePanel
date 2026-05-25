#include "AiAssistantService.h"
#include "../core/AppContext.h"
#include "LogService.h"
#include "Dht11Service.h"
#include "WeatherService.h"
#include "DeviceManagerService.h"
#include "../devices/IDevice.h"
#include "../devices/LightSensorDevice.h"
#include <QDebug>

AiAssistantService::AiAssistantService(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(30000);
    connect(m_timer, &QTimer::timeout, this, &AiAssistantService::evaluate);
    m_timer->start();
}

void AiAssistantService::showSuggestion(const QString &title, const QString &msg,
                                        const QString &actionId)
{
    if (m_visible && m_actionId == actionId)
        return;
    if (m_lastActionId == actionId)
        return;

    m_visible = true;
    m_title = title;
    m_message = msg;
    m_actionId = actionId;
    emit suggestionChanged();
}

void AiAssistantService::accept()
{
    auto &ctx = AppContext::instance();
    auto *dm = ctx.devices();

    if (m_actionId == QStringLiteral("light_on")) {
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->type() == QStringLiteral("light"))
                    d->setOn(true);
            }
        }
    } else if (m_actionId == QStringLiteral("fan_on")) {
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->id() == QStringLiteral("mqtt_fan"))
                    d->setOn(true);
            }
        }
    } else if (m_actionId == QStringLiteral("window_open")) {
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->type() == QStringLiteral("window"))
                    d->setOn(true);
            }
        }
    } else if (m_actionId == QStringLiteral("window_close")) {
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->type() == QStringLiteral("window"))
                    d->setOn(false);
            }
        }
    }

    m_lastActionId = m_actionId;
    dismiss();
    ctx.logs()->info(QStringLiteral("AI 建议已执行: %1").arg(m_actionId));
}

void AiAssistantService::dismiss()
{
    m_visible = false;
    emit suggestionChanged();
}

void AiAssistantService::evaluate()
{
    auto &ctx = AppContext::instance();
    const double temp = ctx.climate()->temperature();
    const double hum = ctx.climate()->humidity();
    const QString weatherHum = ctx.weather()->humidity();

    // 光暗开灯
    for (int i = 0; i < ctx.devices()->rowCount(); ++i) {
        if (auto *ls = qobject_cast<LightSensorDevice *>(ctx.devices()->deviceAt(i))) {
            if (ls->lux() < 300) {
                showSuggestion(QStringLiteral("环境偏暗"),
                               QStringLiteral("是否打开卧室灯？"),
                               QStringLiteral("light_on"));
                return;
            }
        }
    }

    // 高温开风扇
    if (temp > 30) {
        showSuggestion(QStringLiteral("温度过高"),
                       QStringLiteral("当前 %1°C，是否开启风扇？").arg(temp, 0, 'f', 1),
                       QStringLiteral("fan_on"));
        return;
    }

    // 高湿度 + 雨天关窗
    bool rainy = ctx.weather()->condition().contains(QStringLiteral("雨"));
    if (hum > 75 && rainy) {
        showSuggestion(QStringLiteral("湿度较高且下雨"),
                       QStringLiteral("是否关闭窗户？"),
                       QStringLiteral("window_close"));
        return;
    }

    if (hum > 80 && !rainy) {
        showSuggestion(QStringLiteral("室内潮湿"),
                       QStringLiteral("室外湿度 %1，是否开窗通风？").arg(weatherHum),
                       QStringLiteral("window_open"));
        return;
    }
}
