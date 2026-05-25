#include "OtaUpdateService.h"
#include "../core/AppContext.h"
#include "LogService.h"
#include "SettingsService.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCryptographicHash>
#include <QFile>
#include <QDir>
#include <QProcess>
#include <QTemporaryDir>
#include <QCoreApplication>
#include <QTimer>
#include <QDebug>

static const char kAppVersion[] = "1.0.0";

OtaUpdateService::OtaUpdateService(QObject *parent)
    : QObject(parent)
{
    m_nam = new QNetworkAccessManager(this);
    m_installPath = QCoreApplication::applicationFilePath();
    m_stagingDir = QStringLiteral("/tmp/smarthome-ota");

    m_periodic = new QTimer(this);
    m_periodic->setInterval(6 * 3600 * 1000);
    connect(m_periodic, &QTimer::timeout, this, &OtaUpdateService::checkForUpdates);
    m_periodic->start();
    QTimer::singleShot(5000, this, &OtaUpdateService::checkForUpdates);
}

QString OtaUpdateService::currentVersion() const
{
    return QString::fromUtf8(kAppVersion);
}

bool OtaUpdateService::updateAvailable() const
{
    return !m_latestVersion.isEmpty() && m_latestVersion != currentVersion();
}

void OtaUpdateService::setManifestUrl(const QString &url)
{
    m_manifestUrl = url;
}

void OtaUpdateService::checkForUpdates()
{
    if (m_manifestUrl.isEmpty())
        m_manifestUrl = AppContext::instance().settings()->otaManifestUrl();
    m_status = QStringLiteral("检查更新...");
    emit statusChanged();
    fetchManifest();
}

void OtaUpdateService::fetchManifest()
{
    QNetworkRequest req{QUrl(m_manifestUrl)};
    auto *reply = m_nam->get(req);
    connect(reply, &QNetworkReply::finished, this, &OtaUpdateService::onManifestReady);
}

void OtaUpdateService::onManifestReady()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply)
        return;
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        m_status = QStringLiteral("检查失败: ") + reply->errorString();
        emit statusChanged();
        return;
    }

    const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    m_latestVersion = root.value(QStringLiteral("version")).toString();
    m_downloadUrl = root.value(QStringLiteral("downloadUrl")).toString();
    m_expectedSha256 = root.value(QStringLiteral("sha256")).toString().toLower();
    m_signature = root.value(QStringLiteral("signature")).toString();

    m_status = updateAvailable()
                   ? QStringLiteral("发现新版本 %1").arg(m_latestVersion)
                   : QStringLiteral("已是最新版本");
    emit updateInfoChanged();
    emit statusChanged();
    AppContext::instance().logs()->info(m_status);
}

void OtaUpdateService::downloadAndInstall()
{
    if (!updateAvailable() || m_downloadUrl.isEmpty()) {
        emit updateFinished(false, QStringLiteral("无可用更新"));
        return;
    }
    m_status = QStringLiteral("下载中...");
    m_progress = 0;
    emit statusChanged();
    downloadPackage();
}

void OtaUpdateService::downloadPackage()
{
    QNetworkRequest req{QUrl(m_downloadUrl)};
    auto *reply = m_nam->get(req);
    connect(reply, &QNetworkReply::downloadProgress, this, [this](qint64 rec, qint64 tot) {
        if (tot > 0) {
            m_progress = static_cast<int>(rec * 100 / tot);
            emit progressChanged();
        }
    });
    connect(reply, &QNetworkReply::finished, this, &OtaUpdateService::onPackageReady);
}

void OtaUpdateService::onPackageReady()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply)
        return;

    if (reply->error() != QNetworkReply::NoError) {
        m_status = QStringLiteral("下载失败");
        emit statusChanged();
        emit updateFinished(false, reply->errorString());
        reply->deleteLater();
        return;
    }

    QDir().mkpath(m_stagingDir);
    const QString pkgPath = m_stagingDir + QStringLiteral("/update.tar.gz");
    QFile f(pkgPath);
    if (f.open(QIODevice::WriteOnly)) {
        f.write(reply->readAll());
        f.close();
    }
    reply->deleteLater();

    if (!verifyPackage(pkgPath)) {
        emit updateFinished(false, QStringLiteral("校验失败"));
        return;
    }

    if (!installPackage(pkgPath)) {
        rollback();
        emit updateFinished(false, QStringLiteral("安装失败，已回滚"));
        return;
    }

    m_status = QStringLiteral("更新成功，正在重启...");
    emit statusChanged();
    emit updateFinished(true, QStringLiteral("更新成功"));
    restartService();
}

bool OtaUpdateService::verifyPackage(const QString &path) const
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return false;

    const QByteArray hash = QCryptographicHash::hash(f.readAll(), QCryptographicHash::Sha256).toHex();
    f.close();

    if (!m_expectedSha256.isEmpty() && hash.toLower() != m_expectedSha256.toLower()) {
        qWarning() << "[OTA] SHA256 mismatch" << hash << m_expectedSha256;
        return false;
    }
    // signature: 生产环境用 openssl dgst -verify
    if (!m_signature.isEmpty())
        qDebug() << "[OTA] signature present (verify in production)";
    return true;
}

bool OtaUpdateService::installPackage(const QString &path)
{
    const QString extractDir = m_stagingDir + QStringLiteral("/extract");
    QDir().mkpath(extractDir);

    if (QProcess::execute(QStringLiteral("tar"), {QStringLiteral("-xzf"), path, QStringLiteral("-C"), extractDir}) != 0)
        return false;

    const QString newBin = extractDir + QStringLiteral("/appSmartHomePanel");
    if (!QFile::exists(newBin))
        return false;

    const QString oldBin = m_installPath + QStringLiteral(".old");
    QFile::remove(oldBin);
    QFile::rename(m_installPath, oldBin);
    if (!QFile::copy(newBin, m_installPath)) {
        QFile::remove(m_installPath);
        QFile::rename(oldBin, m_installPath);
        return false;
    }
    QFile::setPermissions(m_installPath, QFile::ExeUser | QFile::ReadUser | QFile::WriteUser
                                           | QFile::ExeGroup | QFile::ReadGroup
                                           | QFile::ExeOther | QFile::ReadOther);
    return true;
}

void OtaUpdateService::rollback()
{
    const QString oldBin = m_installPath + QStringLiteral(".old");
    if (QFile::exists(oldBin)) {
        QFile::remove(m_installPath);
        QFile::rename(oldBin, m_installPath);
    }
}

void OtaUpdateService::restartService()
{
    QProcess::startDetached(QStringLiteral("systemctl"), {QStringLiteral("restart"), QStringLiteral("smarthome-panel")});
    QTimer::singleShot(500, qApp, &QCoreApplication::quit);
}
