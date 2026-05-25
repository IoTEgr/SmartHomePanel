#include "SceneService.h"
#include "../core/AppContext.h"
#include "../services/DeviceManagerService.h"
#include "../services/AutomationEngine.h"
#include "../devices/IDevice.h"
#include <QStandardPaths>
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

static QJsonObject action(const QString &deviceId, bool on)
{
    QJsonObject o;
    o.insert(QStringLiteral("deviceId"), deviceId);
    o.insert(QStringLiteral("on"), on);
    return o;
}

SceneService::SceneService(QObject *parent)
    : QAbstractListModel(parent)
{
    load();
}

int SceneService::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_scenes.size();
}

QVariant SceneService::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_scenes.size())
        return {};
    const SceneEntry &s = m_scenes.at(index.row());
    switch (role) {
    case IdRole: return s.id;
    case NameRole: return s.name;
    case IconRole: return s.icon;
    case DescRole: return s.description;
    case ActionsRole: return QString::fromUtf8(QJsonDocument(s.actions).toJson(QJsonDocument::Compact));
    default: return {};
    }
}

QHash<int, QByteArray> SceneService::roleNames() const
{
    return {{IdRole, "sceneId"}, {NameRole, "name"}, {IconRole, "icon"},
            {DescRole, "description"}, {ActionsRole, "actionsJson"}};
}

void SceneService::runScene(int index)
{
    if (index < 0 || index >= m_scenes.size())
        return;
    const SceneEntry &s = m_scenes.at(index);
    auto *dm = AppContext::instance().devices();
    for (const QJsonValue &act : s.actions) {
        const QJsonObject o = act.toObject();
        const QString devId = o.value(QStringLiteral("deviceId")).toString();
        const bool on = o.value(QStringLiteral("on")).toBool();
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->id() == devId)
                    d->setOn(on);
            }
        }
    }
    emit sceneExecuted(s.name);
}

void SceneService::saveAutomation(const QString &jsonRules)
{
    const QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                         + QStringLiteral("/automation.json");
    QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    QFile f(path);
    if (f.open(QIODevice::WriteOnly))
        f.write(jsonRules.toUtf8());
    AppContext::instance().automation()->reload();
}

QString SceneService::loadAutomationJson() const
{
    const QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                         + QStringLiteral("/automation.json");
    QFile f(path);
    if (f.open(QIODevice::ReadOnly))
        return QString::fromUtf8(f.readAll());
    return QStringLiteral(
        "{\n  \"enabled\": true,\n  \"rules\": [\n"
        "    {\"if\": \"lux < 300\", \"then\": \"light_on\", \"cooldownSec\": 120},\n"
        "    {\"if\": \"temp > 30\", \"then\": \"fan_on\", \"cooldownSec\": 120},\n"
        "    {\"if\": \"humidity > 75 && weather contains 雨\", \"then\": \"window_close\", \"cooldownSec\": 300}\n"
        "  ]\n}");
}

void SceneService::load()
{
    m_scenes.clear();
    SceneEntry home;
    home.id = QStringLiteral("home");
    home.name = QStringLiteral("回家模式");
    home.icon = QStringLiteral("🏠");
    home.description = QStringLiteral("开灯、开插座");
    home.actions = QJsonArray{action(QStringLiteral("light1"), true),
                              action(QStringLiteral("relay1"), true)};
    m_scenes.append(home);

    SceneEntry sleep;
    sleep.id = QStringLiteral("sleep");
    sleep.name = QStringLiteral("睡眠模式");
    sleep.icon = QStringLiteral("🌙");
    sleep.description = QStringLiteral("关灯、关窗");
    sleep.actions = QJsonArray{action(QStringLiteral("light1"), false),
                               action(QStringLiteral("win1"), false)};
    m_scenes.append(sleep);

    SceneEntry away;
    away.id = QStringLiteral("away");
    away.name = QStringLiteral("离家模式");
    away.icon = QStringLiteral("🚪");
    away.description = QStringLiteral("关闭所有设备");
    away.actions = QJsonArray{action(QStringLiteral("relay1"), false)};
    m_scenes.append(away);
}
