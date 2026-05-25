#include "LogService.h"
#include <QStandardPaths>
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

LogService::LogService(QObject *parent)
    : QAbstractListModel(parent)
{
    initDb();
    clearAll();
    info(QStringLiteral("智能家居面板已启动"));
}

LogService::~LogService()
{
    if (m_db.isOpen())
        m_db.close();
}

bool LogService::initDb()
{
    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("logs"));
    m_db.setDatabaseName(dbPath());
    if (!m_db.open()) {
        qWarning() << "[Log]" << m_db.lastError().text();
        return false;
    }
    QSqlQuery q(m_db);
    q.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS logs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "ts TEXT, level TEXT, message TEXT)"));
    return true;
}

QString LogService::dbPath() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/app_logs.db");
}

int LogService::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_rows.size();
}

QVariant LogService::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_rows.size())
        return {};
    const LogRow &r = m_rows.at(index.row());
    switch (role) {
    case TimeRole: return r.time;
    case LevelRole: return r.level;
    case MessageRole: return r.message;
    default: return {};
    }
}

QHash<int, QByteArray> LogService::roleNames() const
{
    return {{TimeRole, "time"}, {LevelRole, "level"}, {MessageRole, "message"}};
}

void LogService::clearAll()
{
    beginResetModel();
    m_rows.clear();
    endResetModel();
    if (m_db.isOpen()) {
        QSqlQuery q(m_db);
        q.exec(QStringLiteral("DELETE FROM logs"));
    }
}

void LogService::append(Level level, const QString &msg)
{
    const QString ts = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd hh:mm:ss"));
    QString lvl = QStringLiteral("INFO");
    if (level == Warning)
        lvl = QStringLiteral("WARN");
    if (level == Error)
        lvl = QStringLiteral("ERROR");

    if (m_db.isOpen()) {
        QSqlQuery q(m_db);
        q.prepare(QStringLiteral("INSERT INTO logs (ts, level, message) VALUES (?,?,?)"));
        q.addBindValue(ts);
        q.addBindValue(lvl);
        q.addBindValue(msg);
        q.exec();
    }

    qInfo().noquote() << "[Log]" << lvl << msg;

    beginInsertRows(QModelIndex(), 0, 0);
    m_rows.prepend({ts, lvl, msg});
    if (m_rows.size() > 500)
        m_rows.removeLast();
    endInsertRows();
    emit logAppended();
}

void LogService::info(const QString &msg) { append(Info, msg); }
void LogService::warn(const QString &msg) { append(Warning, msg); }
void LogService::error(const QString &msg) { append(Error, msg); }

void LogService::reload()
{
    if (!m_db.isOpen())
        return;
    beginResetModel();
    m_rows.clear();
    QSqlQuery q(m_db);
    q.exec(QStringLiteral("SELECT ts, level, message FROM logs ORDER BY id DESC LIMIT 200"));
    while (q.next())
        m_rows.append({q.value(0).toString(), q.value(1).toString(), q.value(2).toString()});
    endResetModel();
}
