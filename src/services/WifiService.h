#ifndef WIFISERVICE_H
#define WIFISERVICE_H

#include <QAbstractListModel>
#include <QString>
#include <QTimer>
#include <QProcess>

struct WifiEntry {
    QString ssid;
    int signal = 0;
    bool connected = false;
    bool secured = true;
};

class WifiService : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(QString connectedSsid READ connectedSsid NOTIFY scanFinished)
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY scanFinished)
    Q_PROPERTY(int count READ count NOTIFY scanFinished)

public:
    enum Roles { SsidRole = Qt::UserRole + 1, SignalRole, ConnectedRole, SecuredRole };

    explicit WifiService(QObject *parent = nullptr);

    QString connectedSsid() const { return m_connectedSsid; }
    bool scanning() const { return m_scanning; }
    QString lastError() const { return m_lastError; }
    int count() const { return m_networks.size(); }

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void scan();
    Q_INVOKABLE void setAutoRefresh(bool enabled);
    Q_INVOKABLE bool connectNetwork(const QString &ssid, const QString &password);
    Q_INVOKABLE void cancelConnect() { m_pendingSsid.clear(); }

signals:
    void scanFinished();
    void scanningChanged();
    void connectFinished(bool ok, const QString &message);
    void connectRequested(const QString &ssid);

private slots:
    void onRescanFinished();
    void onListFinished();

private:
    void parseNmcliOutput(const QByteArray &raw);
    void sortNetworks();
    void finishScanError(const QString &msg);

    QList<WifiEntry> m_networks;
    QString m_connectedSsid;
    QString m_pendingSsid;
    QString m_lastError;
    bool m_scanning = false;
    QTimer *m_autoTimer = nullptr;
    QProcess *m_rescanProc = nullptr;
    QProcess *m_listProc = nullptr;
};

#endif
