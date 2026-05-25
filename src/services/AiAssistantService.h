#ifndef AIASSISTANTSERVICE_H
#define AIASSISTANTSERVICE_H

#include <QObject>
#include <QTimer>

/**
 * @brief 环境感知 AI 建议 — 根据传感器/天气推送灵动岛式提示
 */
class AiAssistantService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool visible READ visible NOTIFY suggestionChanged)
    Q_PROPERTY(QString title READ title NOTIFY suggestionChanged)
    Q_PROPERTY(QString message READ message NOTIFY suggestionChanged)
    Q_PROPERTY(QString actionId READ actionId NOTIFY suggestionChanged)

public:
    explicit AiAssistantService(QObject *parent = nullptr);

    bool visible() const { return m_visible; }
    QString title() const { return m_title; }
    QString message() const { return m_message; }
    QString actionId() const { return m_actionId; }

    Q_INVOKABLE void accept();
    Q_INVOKABLE void dismiss();

signals:
    void suggestionChanged();

private:
    void evaluate();
    void showSuggestion(const QString &title, const QString &msg, const QString &actionId);

    QTimer *m_timer = nullptr;
    bool m_visible = false;
    QString m_title;
    QString m_message;
    QString m_actionId;
    QString m_lastActionId;
};

#endif
