#ifndef LOGSERVICE_H
#define LOGSERVICE_H

#include <QAbstractListModel>
#include <QSqlDatabase>

class LogService : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { TimeRole = Qt::UserRole + 1, LevelRole, MessageRole };
    enum Level { Info, Warning, Error };

    explicit LogService(QObject *parent = nullptr);
    ~LogService() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void info(const QString &msg);
    Q_INVOKABLE void warn(const QString &msg);
    Q_INVOKABLE void error(const QString &msg);
    Q_INVOKABLE void reload();
    Q_INVOKABLE void clearAll();

signals:
    void logAppended();

private:
    void append(Level level, const QString &msg);
    bool initDb();
    QString dbPath() const;

    struct LogRow { QString time; QString level; QString message; };
    QList<LogRow> m_rows;
    QSqlDatabase m_db;
};

#endif
