#ifndef AUTOMATIONENGINE_H
#define AUTOMATIONENGINE_H

#include <QObject>
#include <QTimer>
#include <QHash>
#include <QJsonArray>

struct AutomationRule {
    QString condition;
    QString action;
    int cooldownSec = 60;
};

/**
 * @brief 自动化 JSON 规则引擎
 *
 * 支持条件: lux, temp, humidity, weather
 * 运算符: < > <= >= == contains
 * 组合: &&
 * 动作: light_on/off, fan_on/off, window_open/close, relay_on/off, device:<id>:<on|off>
 */
class AutomationEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(int ruleCount READ ruleCount NOTIFY rulesChanged)
    Q_PROPERTY(QString lastRunSummary READ lastRunSummary NOTIFY lastRunSummaryChanged)

public:
    explicit AutomationEngine(QObject *parent = nullptr);

    bool enabled() const { return m_enabled; }
    void setEnabled(bool v);
    int ruleCount() const { return m_rules.size(); }
    QString lastRunSummary() const { return m_lastRunSummary; }

    Q_INVOKABLE void reload();
    Q_INVOKABLE void evaluateNow();

signals:
    void enabledChanged();
    void rulesChanged();
    void lastRunSummaryChanged();
    void ruleTriggered(const QString &action, const QString &condition);

private:
    void evaluate();
    bool evalCondition(const QString &expr) const;
    bool evalClause(const QString &clause) const;
    double contextValue(const QString &key) const;
    void executeAction(const QString &action);
    QString automationPath() const;

    QTimer *m_timer = nullptr;
    QList<AutomationRule> m_rules;
    QHash<QString, qint64> m_lastFiredMs;
    bool m_enabled = true;
    QString m_lastRunSummary;
};

#endif
