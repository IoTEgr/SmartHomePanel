#ifndef WEATHERSERVICE_H
#define WEATHERSERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QTimer>
#include <QVariantList>

/** 易客天气 API — 需在设置中配置 appid/appsecret */
class WeatherService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString city READ city NOTIFY weatherUpdated)
    Q_PROPERTY(QString condition READ condition NOTIFY weatherUpdated)
    Q_PROPERTY(QString temperature READ temperature NOTIFY weatherUpdated)
    Q_PROPERTY(QString tempHigh READ tempHigh NOTIFY weatherUpdated)
    Q_PROPERTY(QString tempLow READ tempLow NOTIFY weatherUpdated)
    Q_PROPERTY(QString humidity READ humidity NOTIFY weatherUpdated)
    Q_PROPERTY(QString iconUrl READ iconUrl NOTIFY weatherUpdated)
    Q_PROPERTY(bool ready READ ready NOTIFY weatherUpdated)
    Q_PROPERTY(bool fetching READ fetching NOTIFY fetchingChanged)
    Q_PROPERTY(bool fetchSettled READ fetchSettled NOTIFY fetchSettledChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY weatherUpdated)
    Q_PROPERTY(QVariantList forecast READ forecast NOTIFY weatherUpdated)

public:
    explicit WeatherService(QObject *parent = nullptr);

    QString city() const { return m_city; }
    QString condition() const { return m_condition; }
    QString temperature() const { return m_temp; }
    QString tempHigh() const { return m_tempHigh; }
    QString tempLow() const { return m_tempLow; }
    QString humidity() const { return m_humidity; }
    QString iconUrl() const { return m_iconUrl; }
    bool ready() const { return m_ready; }
    bool fetching() const { return m_fetching; }
    bool fetchSettled() const { return m_fetchSettled; }
    QString lastError() const { return m_lastError; }
    QVariantList forecast() const { return m_forecast; }

    Q_INVOKABLE void setApiCredentials(const QString &appId, const QString &appSecret);
    Q_INVOKABLE void setCity(const QString &city);
    Q_INVOKABLE void refresh();
    Q_INVOKABLE QString iconForWeather(const QString &weaImg, const QString &weaText) const;

signals:
    void weatherUpdated();
    void fetchingChanged();
    void fetchSettledChanged();
    void fetchError(const QString &msg);

private:
    void beginFetch();
    void markFetchSettled();
    void startRequest(const QString &cityQuery);
    void onFinished();
    static QString iconPath(const QString &baseName);
    static QString resolveIconName(const QString &weaImg, const QString &weaText);

    QNetworkAccessManager *m_nam = nullptr;
    QTimer *m_timer = nullptr;
    QString m_appId;
    QString m_appSecret;
    QString m_city = QStringLiteral("深圳");
    QString m_displayCity;
    QString m_condition;
    QString m_temp;
    QString m_tempHigh;
    QString m_tempLow;
    QString m_humidity;
    QString m_iconUrl;
    QString m_lastError;
    bool m_ready = false;
    bool m_fetching = false;
    bool m_fetchSettled = false;
    bool m_triedFallbackCity = false;
    QVariantList m_forecast;
};

#endif
