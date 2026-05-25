#ifndef OTAUPDATESERVICE_H
#define OTAUPDATESERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QTimer>

class OtaUpdateService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentVersion READ currentVersion CONSTANT)
    Q_PROPERTY(QString latestVersion READ latestVersion NOTIFY updateInfoChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(bool updateAvailable READ updateAvailable NOTIFY updateInfoChanged)

public:
    explicit OtaUpdateService(QObject *parent = nullptr);

    QString currentVersion() const;
    QString latestVersion() const { return m_latestVersion; }
    QString status() const { return m_status; }
    int progress() const { return m_progress; }
    bool updateAvailable() const;

    Q_INVOKABLE void checkForUpdates();
    Q_INVOKABLE void downloadAndInstall();
    Q_INVOKABLE void setManifestUrl(const QString &url);

signals:
    void updateInfoChanged();
    void statusChanged();
    void progressChanged();
    void updateFinished(bool success, const QString &message);

private:
    void fetchManifest();
    void onManifestReady();
    void downloadPackage();
    void onPackageReady();
    bool verifyPackage(const QString &path) const;
    bool installPackage(const QString &path);
    void rollback();
    void restartService();

    QNetworkAccessManager *m_nam = nullptr;
    QTimer *m_periodic = nullptr;
    QString m_manifestUrl;
    QString m_latestVersion;
    QString m_downloadUrl;
    QString m_expectedSha256;
    QString m_signature;
    QString m_status = QStringLiteral("就绪");
    int m_progress = 0;
    QString m_stagingDir;
    QString m_installPath;
};

#endif
