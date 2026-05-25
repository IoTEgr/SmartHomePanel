#include "AutomationEngine.h"
#include "../core/AppContext.h"
#include "../services/Dht11Service.h"
#include "../services/WeatherService.h"
#include "../services/DeviceManagerService.h"
#include "../services/LogService.h"
#include "../devices/IDevice.h"
#include "../devices/LightSensorDevice.h"
#include <QStandardPaths>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QRegularExpression>
#include <QDebug>

AutomationEngine::AutomationEngine(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(8000);
    connect(m_timer, &QTimer::timeout, this, &AutomationEngine::evaluate);
    reload();
    m_timer->start();
}

void AutomationEngine::setEnabled(bool v)
{
    if (m_enabled == v)
        return;
    m_enabled = v;
    emit enabledChanged();
}

QString AutomationEngine::automationPath() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return dir + QStringLiteral("/automation.json");
}

void AutomationEngine::reload()
{
    m_rules.clear();
    QFile f(automationPath());
    if (!f.open(QIODevice::ReadOnly)) {
        // 默认规则
        m_rules.append({QStringLiteral("lux < 300"), QStringLiteral("light_on"), 120});
        m_rules.append({QStringLiteral("temp > 30"), QStringLiteral("fan_on"), 120});
        m_rules.append({QStringLiteral("humidity > 75 && weather contains 雨"),
                        QStringLiteral("window_close"), 300});
        emit rulesChanged();
        return;
    }

    const QJsonObject root = QJsonDocument::fromJson(f.readAll()).object();
    m_enabled = root.value(QStringLiteral("enabled")).toBool(true);
    const QJsonArray arr = root.value(QStringLiteral("rules")).toArray();
    for (const QJsonValue &v : arr) {
        const QJsonObject o = v.toObject();
        AutomationRule r;
        r.condition = o.value(QStringLiteral("if")).toString();
        r.action = o.value(QStringLiteral("then")).toString();
        r.cooldownSec = o.value(QStringLiteral("cooldownSec")).toInt(60);
        if (!r.condition.isEmpty() && !r.action.isEmpty())
            m_rules.append(r);
    }
    emit enabledChanged();
    emit rulesChanged();
}

void AutomationEngine::evaluateNow()
{
    evaluate();
}

double AutomationEngine::contextValue(const QString &key) const
{
    auto &ctx = AppContext::instance();
    if (key == QStringLiteral("lux")) {
        auto *dm = ctx.devices();
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *ls = qobject_cast<LightSensorDevice *>(dm->deviceAt(i)))
                return ls->lux();
        }
        return 500;
    }
    if (key == QStringLiteral("temp"))
        return ctx.climate()->temperature();
    if (key == QStringLiteral("humidity"))
        return ctx.climate()->humidity();
    return 0;
}

bool AutomationEngine::evalClause(const QString &clause) const
{
    QString c = clause.trimmed();
    QString op;
    QString rhs;

    static const QRegularExpression re(
        QStringLiteral(R"(^(\w+)\s*(contains|<=|>=|==|<|>)\s*(.+)$)"));
    const QRegularExpressionMatch m = re.match(c);
    if (!m.hasMatch())
        return false;

    const QString key = m.captured(1);
    op = m.captured(2);
    rhs = m.captured(3).trimmed();
    if (rhs.startsWith(QLatin1Char('"')) && rhs.endsWith(QLatin1Char('"')))
        rhs = rhs.mid(1, rhs.size() - 2);

    if (key == QStringLiteral("weather")) {
        const QString cond = AppContext::instance().weather()->condition();
        if (op == QStringLiteral("contains"))
            return cond.contains(rhs);
        if (op == QStringLiteral("=="))
            return cond == rhs;
        return false;
    }

    const double left = contextValue(key);
    bool ok = false;
    const double right = rhs.toDouble(&ok);
    if (!ok)
        return false;

    if (op == QLatin1String("<"))
        return left < right;
    if (op == QLatin1String(">"))
        return left > right;
    if (op == QLatin1String("<="))
        return left <= right;
    if (op == QLatin1String(">="))
        return left >= right;
    if (op == QLatin1String("=="))
        return qAbs(left - right) < 0.01;
    return false;
}

bool AutomationEngine::evalCondition(const QString &expr) const
{
    const QStringList parts = expr.split(QStringLiteral("&&"), Qt::SkipEmptyParts);
    for (const QString &p : parts) {
        if (!evalClause(p.trimmed()))
            return false;
    }
    return !parts.isEmpty();
}

void AutomationEngine::executeAction(const QString &action)
{
    auto *dm = AppContext::instance().devices();

    auto setDevice = [&](const QString &id, bool on) {
        for (int i = 0; i < dm->rowCount(); ++i) {
            if (auto *d = qobject_cast<IDevice *>(dm->deviceAt(i))) {
                if (d->id() == id)
                    d->setOn(on);
            }
        }
    };

    if (action == QStringLiteral("light_on"))
        setDevice(QStringLiteral("light1"), true);
    else if (action == QStringLiteral("light_off"))
        setDevice(QStringLiteral("light1"), false);
    else if (action == QStringLiteral("fan_on"))
        setDevice(QStringLiteral("mqtt_fan"), true);
    else if (action == QStringLiteral("fan_off"))
        setDevice(QStringLiteral("mqtt_fan"), false);
    else if (action == QStringLiteral("window_open"))
        setDevice(QStringLiteral("win1"), true);
    else if (action == QStringLiteral("window_close"))
        setDevice(QStringLiteral("win1"), false);
    else if (action == QStringLiteral("relay_on"))
        setDevice(QStringLiteral("relay1"), true);
    else if (action == QStringLiteral("relay_off"))
        setDevice(QStringLiteral("relay1"), false);
    else if (action.startsWith(QStringLiteral("device:"))) {
        const QStringList p = action.split(QLatin1Char(':'));
        if (p.size() >= 3)
            setDevice(p.at(1), p.at(2) == QStringLiteral("on"));
    }
}

void AutomationEngine::evaluate()
{
    if (!m_enabled || m_rules.isEmpty())
        return;

    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    int fired = 0;

    for (const AutomationRule &rule : m_rules) {
        if (!evalCondition(rule.condition))
            continue;

        const qint64 last = m_lastFiredMs.value(rule.action, 0);
        if (now - last < rule.cooldownSec * 1000LL)
            continue;

        executeAction(rule.action);
        m_lastFiredMs.insert(rule.action, now);
        ++fired;

        const QString msg = QStringLiteral("[自动化] %1 → %2").arg(rule.condition, rule.action);
        AppContext::instance().logs()->info(msg);
        emit ruleTriggered(rule.action, rule.condition);
    }

    m_lastRunSummary = fired > 0
                           ? QStringLiteral("本轮执行 %1 条规则").arg(fired)
                           : QStringLiteral("无匹配规则");
    emit lastRunSummaryChanged();
}
