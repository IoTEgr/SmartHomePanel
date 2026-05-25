#ifndef CAMERASERVICE_H
#define CAMERASERVICE_H

#include <QAbstractListModel>
#include <QJsonArray>

struct CameraEntry {
    QString id;
    QString name;
    QString ip;
    QString rtspUrl;
};

class CameraService : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
    Q_PROPERTY(int fullscreenIndex READ fullscreenIndex WRITE setFullscreenIndex NOTIFY fullscreenChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        IpRole,
        RtspUrlRole
    };
    Q_ENUM(Roles)

    explicit CameraService(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int fullscreenIndex() const { return m_fullscreen; }
    void setFullscreenIndex(int idx);

    Q_INVOKABLE void addCamera(const QString &name, const QString &ip,
                               const QString &rtspPath = QStringLiteral(":8554/live"));
    Q_INVOKABLE void removeCamera(int index);
    Q_INVOKABLE QString rtspUrlAt(int index) const;
    Q_INVOKABLE QString nameAt(int index) const;
    Q_INVOKABLE QString ipAt(int index) const;

signals:
    void countChanged();
    void fullscreenChanged();

private:
    void load();
    void save();
    QString configPath() const;

    QList<CameraEntry> m_cameras;
    int m_fullscreen = -1;
};

#endif
