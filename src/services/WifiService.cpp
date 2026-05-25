#include "WifiService.h"
#include <QDebug>
#include <QProcess>
#include <algorithm>

static QStringList splitNmcliEscapedLine(const QByteArray &line)
{
    QStringList fields;
    QString cur;
    for (int i = 0; i < line.size(); ++i) {
        const char c = line.at(i);
        if (c == '\\' && i + 1 < line.size()) {
            cur += QChar(line.at(++i));
            continue;
        }
        if (c == ':') {
            fields.append(cur);
            cur.clear();
            continue;
        }
        cur += QChar::fromLatin1(c);
    }
    fields.append(cur);
    return fields;
}

static QString queryActiveWifiSsid()
{
    auto readActiveFromWifiList = []() -> QString {
        QProcess p;
        p.start(QStringLiteral("nmcli"),
                {QStringLiteral("-t"), QStringLiteral("-e"), QStringLiteral("yes"),
                 QStringLiteral("-f"), QStringLiteral("ACTIVE,SSID"),
                 QStringLiteral("dev"), QStringLiteral("wifi")});
        if (!p.waitForFinished(5000))
            return {};
        const QList<QByteArray> lines = p.readAllStandardOutput().split('\n');
        for (const QByteArray &line : lines) {
            if (line.trimmed().isEmpty())
                continue;
            const QStringList parts = splitNmcliEscapedLine(line.trimmed());
            if (parts.size() < 2)
                continue;
            const QString active = parts.at(0).trimmed().toLower();
            if (active == QStringLiteral("yes") || active == QStringLiteral("true")
                || active.contains(QLatin1Char('*'))) {
                const QString ssid = parts.at(1).trimmed();
                if (!ssid.isEmpty() && ssid != QStringLiteral("--"))
                    return ssid;
            }
        }
        return {};
    };

    QString ssid = readActiveFromWifiList();
    if (!ssid.isEmpty())
        return ssid;

    QProcess dev;
    dev.start(QStringLiteral("nmcli"),
              {QStringLiteral("-t"), QStringLiteral("-f"), QStringLiteral("GENERAL.CONNECTION"),
               QStringLiteral("dev"), QStringLiteral("show"), QStringLiteral("wlan0")});
    if (dev.waitForFinished(3000)) {
        const QString name = QString::fromUtf8(dev.readAllStandardOutput()).trimmed();
        if (!name.isEmpty() && name != QStringLiteral("--"))
            return name;
    }
    return {};
}

WifiService::WifiService(QObject *parent)
    : QAbstractListModel(parent)
{
    m_autoTimer = new QTimer(this);
    m_autoTimer->setInterval(15000);
    connect(m_autoTimer, &QTimer::timeout, this, &WifiService::scan);
}

void WifiService::setAutoRefresh(bool enabled)
{
    if (enabled)
        m_autoTimer->start();
    else
        m_autoTimer->stop();
}

int WifiService::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_networks.size();
}

QVariant WifiService::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_networks.size())
        return {};
    const WifiEntry &e = m_networks.at(index.row());
    switch (role) {
    case SsidRole: return e.ssid;
    case SignalRole: return e.signal;
    case ConnectedRole: return e.connected;
    case SecuredRole: return e.secured;
    default: return {};
    }
}

QHash<int, QByteArray> WifiService::roleNames() const
{
    return {{SsidRole, "ssid"}, {SignalRole, "signal"}, {ConnectedRole, "connected"}, {SecuredRole, "secured"}};
}

void WifiService::finishScanError(const QString &msg)
{
    m_lastError = msg;
    qWarning() << "[Wifi]" << msg;
    m_scanning = false;
    emit scanningChanged();
    emit scanFinished();
}

void WifiService::scan()
{
    if (m_scanning)
        return;

    if (m_rescanProc) {
        m_rescanProc->kill();
        m_rescanProc->deleteLater();
        m_rescanProc = nullptr;
    }
    if (m_listProc) {
        m_listProc->kill();
        m_listProc->deleteLater();
        m_listProc = nullptr;
    }

    m_scanning = true;
    m_lastError.clear();
    emit scanningChanged();

    m_rescanProc = new QProcess(this);
    connect(m_rescanProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &WifiService::onRescanFinished);
    m_rescanProc->start(QStringLiteral("nmcli"),
                        {QStringLiteral("dev"), QStringLiteral("wifi"),
                         QStringLiteral("rescan")});
}

void WifiService::onRescanFinished()
{
    if (m_rescanProc) {
        m_rescanProc->deleteLater();
        m_rescanProc = nullptr;
    }

    m_listProc = new QProcess(this);
    connect(m_listProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &WifiService::onListFinished);

    // 带 rescan 的列表（新版 nmcli）
    m_listProc->start(QStringLiteral("nmcli"),
                      {QStringLiteral("-t"), QStringLiteral("-e"), QStringLiteral("yes"),
                       QStringLiteral("-f"), QStringLiteral("IN-USE,SSID,SIGNAL,SECURITY"),
                       QStringLiteral("dev"), QStringLiteral("wifi"),
                       QStringLiteral("list"), QStringLiteral("--rescan"), QStringLiteral("yes")});
}

void WifiService::onListFinished()
{
    if (!m_listProc)
        return;

    const int code = m_listProc->exitCode();
    QByteArray out = m_listProc->readAllStandardOutput();
    const QByteArray errOut = m_listProc->readAllStandardError();
    m_listProc->deleteLater();
    m_listProc = nullptr;

    if (code != 0 || out.trimmed().isEmpty()) {
        m_listProc = new QProcess(this);
        connect(m_listProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [this](int exitCode) {
                    if (!m_listProc)
                        return;
                    QByteArray plain = m_listProc->readAllStandardOutput();
                    const QByteArray err = m_listProc->readAllStandardError();
                    m_listProc->deleteLater();
                    m_listProc = nullptr;
                    if (exitCode != 0 || plain.trimmed().isEmpty()) {
                        const QString msg = QString::fromUtf8(err).trimmed();
                        finishScanError(msg.isEmpty() ? QStringLiteral("nmcli 列表失败") : msg);
                        return;
                    }
                    parseNmcliOutput(plain);
                    m_scanning = false;
                    emit scanningChanged();
                    emit scanFinished();
                });
        m_listProc->start(QStringLiteral("nmcli"),
                          {QStringLiteral("-t"), QStringLiteral("-e"), QStringLiteral("yes"),
                           QStringLiteral("-f"), QStringLiteral("IN-USE,SSID,SIGNAL,SECURITY"),
                           QStringLiteral("dev"), QStringLiteral("wifi"),
                           QStringLiteral("list")});
        return;
    }

    Q_UNUSED(errOut);
    parseNmcliOutput(out);
    m_scanning = false;
    emit scanningChanged();
    emit scanFinished();
}

void WifiService::parseNmcliOutput(const QByteArray &raw)
{
    beginResetModel();
    m_networks.clear();
    m_connectedSsid = queryActiveWifiSsid();

    const QList<QByteArray> lines = raw.split('\n');
    for (const QByteArray &line : lines) {
        if (line.trimmed().isEmpty())
            continue;
        const QStringList parts = splitNmcliEscapedLine(line.trimmed());
        if (parts.size() < 4)
            continue;

        const QString inUse = parts.at(0).trimmed();
        QString ssid = parts.at(1).trimmed();
        if (ssid.isEmpty() || ssid == QStringLiteral("--"))
            continue;

        WifiEntry e;
        e.ssid = ssid;
        e.signal = parts.at(2).trimmed().toInt();
        const QString inLower = inUse.toLower();
        e.connected = (inLower == QStringLiteral("yes") || inLower == QStringLiteral("*")
                       || inLower.contains(QLatin1Char('*'))
                       || (!m_connectedSsid.isEmpty() && ssid == m_connectedSsid));
        const QString sec = parts.at(3).trimmed();
        e.secured = !sec.isEmpty() && sec != QStringLiteral("--");

        if (e.connected)
            m_connectedSsid = e.ssid;

        bool merged = false;
        for (WifiEntry &existing : m_networks) {
            if (existing.ssid == e.ssid) {
                if (e.connected)
                    existing.connected = true;
                if (e.signal > existing.signal)
                    existing.signal = e.signal;
                merged = true;
                break;
            }
        }
        if (!merged)
            m_networks.append(e);
    }

    if (!m_connectedSsid.isEmpty()) {
        bool found = false;
        for (WifiEntry &e : m_networks) {
            if (e.ssid == m_connectedSsid) {
                e.connected = true;
                found = true;
            }
        }
        if (!found) {
            WifiEntry cur;
            cur.ssid = m_connectedSsid;
            cur.signal = 100;
            cur.connected = true;
            cur.secured = true;
            m_networks.prepend(cur);
        }
    }

    if (m_networks.isEmpty())
        m_lastError = QStringLiteral("未发现 WiFi，请确认已启用 wlan0");

    sortNetworks();
    endResetModel();
}

void WifiService::sortNetworks()
{
    std::stable_sort(m_networks.begin(), m_networks.end(), [](const WifiEntry &a, const WifiEntry &b) {
        if (a.connected != b.connected)
            return a.connected > b.connected;
        return a.signal > b.signal;
    });
}

bool WifiService::connectNetwork(const QString &ssid, const QString &password)
{
    m_pendingSsid = ssid;
    QStringList args = {QStringLiteral("dev"), QStringLiteral("wifi"), QStringLiteral("connect"), ssid};
    if (!password.isEmpty())
        args << QStringLiteral("password") << password;

    const int code = QProcess::execute(QStringLiteral("nmcli"), args);
    const bool ok = (code == 0);
    emit connectFinished(ok, ok ? QStringLiteral("已连接 %1").arg(ssid)
                              : QStringLiteral("连接失败，请检查密码或权限"));
    if (ok)
        scan();
    return ok;
}
