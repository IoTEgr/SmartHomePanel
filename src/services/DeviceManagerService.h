#ifndef DEVICEMANAGERSERVICE_H
#define DEVICEMANAGERSERVICE_H

#include <QAbstractListModel>
#include <QVector>

class IDevice;

class DeviceManagerService : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        DeviceRole = Qt::UserRole + 1
    };

    explicit DeviceManagerService(QObject *parent = nullptr);
    ~DeviceManagerService() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE QObject *deviceAt(int index) const;
    Q_INVOKABLE void toggleDevice(int index);
    Q_INVOKABLE void reloadFromConfig();

signals:
    void countChanged();

private:
    void loadDefaults();
    QVector<IDevice *> m_devices;
};

#endif
