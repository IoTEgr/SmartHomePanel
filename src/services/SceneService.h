#ifndef SCENESERVICE_H
#define SCENESERVICE_H

#include <QAbstractListModel>
#include <QJsonArray>

struct SceneEntry {
    QString id;
    QString name;
    QString icon;
    QString description;
    QJsonArray actions;
};

class SceneService : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { IdRole = Qt::UserRole + 1, NameRole, IconRole, DescRole, ActionsRole };

    explicit SceneService(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void runScene(int index);
    Q_INVOKABLE void saveAutomation(const QString &jsonRules);
    Q_INVOKABLE QString loadAutomationJson() const;

signals:
    void sceneExecuted(const QString &name);

private:
    void load();
    QList<SceneEntry> m_scenes;
};

#endif
