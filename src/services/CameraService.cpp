#include "CameraService.h"
#include "LogService.h"
#include "core/AppContext.h"
#include <QStandardPaths>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDir>
#include <QUuid>
#include <QDebug>

static const QString kCanonicalRtsp = QStringLiteral("rtsp://192.168.31.189:8554/live");
static const QString kCanonicalIp = QStringLiteral("192.168.31.189");

CameraService::CameraService(QObject *parent)
    : QAbstractListModel(parent)
{
    load();
}

int CameraService::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_cameras.size();
}

QVariant CameraService::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_cameras.size())
        return {};

    const CameraEntry &c = m_cameras.at(index.row());
    switch (role) {
    case IdRole: return c.id;
    case NameRole: return c.name;
    case IpRole: return c.ip;
    case RtspUrlRole: return c.rtspUrl;
    default: return {};
    }
}

QHash<int, QByteArray> CameraService::roleNames() const
{
    return {{IdRole, "cameraId"}, {NameRole, "name"}, {IpRole, "ip"}, {RtspUrlRole, "rtspUrl"}};
}

void CameraService::setFullscreenIndex(int idx)
{
    if (m_fullscreen == idx)
        return;
    m_fullscreen = idx;
    emit fullscreenChanged();
}

void CameraService::addCamera(const QString &name, const QString &ip, const QString &rtspPath)
{
    Q_UNUSED(ip);
    Q_UNUSED(rtspPath);
    CameraEntry e;
    e.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    e.name = name;
    e.ip = kCanonicalIp;
    e.rtspUrl = kCanonicalRtsp;

    beginInsertRows(QModelIndex(), m_cameras.size(), m_cameras.size());
    m_cameras.append(e);
    endInsertRows();
    save();
    emit countChanged();
    if (LogService *log = AppContext::instance().logs())
        log->info(QStringLiteral("摄像头: 已添加 [%1] %2").arg(name, e.rtspUrl));
}

void CameraService::removeCamera(int index)
{
    if (index < 0 || index >= m_cameras.size())
        return;
    beginRemoveRows(QModelIndex(), index, index);
    m_cameras.removeAt(index);
    endRemoveRows();
    if (m_fullscreen == index)
        setFullscreenIndex(-1);
    save();
    emit countChanged();
}

QString CameraService::rtspUrlAt(int index) const
{
    if (index < 0 || index >= m_cameras.size())
        return {};
    return m_cameras.at(index).rtspUrl;
}

QString CameraService::nameAt(int index) const
{
    if (index < 0 || index >= m_cameras.size())
        return {};
    return m_cameras.at(index).name;
}

QString CameraService::ipAt(int index) const
{
    if (index < 0 || index >= m_cameras.size())
        return {};
    return m_cameras.at(index).ip;
}

QString CameraService::configPath() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/cameras.json");
}

void CameraService::load()
{
    beginResetModel();
    m_cameras.clear();

    bool migratedRtsp = false;
    QFile f(configPath());
    if (f.open(QIODevice::ReadOnly)) {
        const QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
        for (const QJsonValue &v : arr) {
            const QJsonObject o = v.toObject();
            CameraEntry e;
            e.id = o.value(QStringLiteral("id")).toString();
            e.name = o.value(QStringLiteral("name")).toString();
            e.ip = o.value(QStringLiteral("ip")).toString();
            e.rtspUrl = o.value(QStringLiteral("rtspUrl")).toString();
            if (e.id == QStringLiteral("default-board-cam"))
                e.name = QStringLiteral("卧室");
            if (e.rtspUrl != kCanonicalRtsp) {
                e.rtspUrl = kCanonicalRtsp;
                e.ip = kCanonicalIp;
                migratedRtsp = true;
            }
            m_cameras.append(e);
        }
    }
    if (migratedRtsp)
        save();

    if (m_cameras.isEmpty()) {
        CameraEntry e;
        e.id = QStringLiteral("default-board-cam");
        e.name = QStringLiteral("卧室");
        e.ip = kCanonicalIp;
        e.rtspUrl = kCanonicalRtsp;
        m_cameras.append(e);
        save();
    }
    endResetModel();
    emit countChanged();

    if (LogService *log = AppContext::instance().logs()) {
        log->info(QStringLiteral("摄像头: 已加载 %1 路").arg(m_cameras.size()));
        for (const CameraEntry &e : m_cameras)
            log->info(QStringLiteral("摄像头: [%1] %2").arg(e.name, e.rtspUrl));
    }
    qInfo() << "[Camera] loaded" << m_cameras.size() << "streams";
}

void CameraService::save()
{
    QJsonArray arr;
    for (const CameraEntry &e : m_cameras) {
        QJsonObject o;
        o.insert(QStringLiteral("id"), e.id);
        o.insert(QStringLiteral("name"), e.name);
        o.insert(QStringLiteral("ip"), e.ip);
        o.insert(QStringLiteral("rtspUrl"), e.rtspUrl);
        arr.append(o);
    }
    QFile f(configPath());
    if (f.open(QIODevice::WriteOnly))
        f.write(QJsonDocument(arr).toJson());
}
