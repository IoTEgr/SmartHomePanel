#include "WeatherService.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrlQuery>
#include <QDate>
#include <QTimer>
#include <QDebug>

static const char kIconPrefix[] = "qrc:/qt/qml/SmartHomePanel/qml/assets/icons/type/";

QString WeatherService::iconPath(const QString &baseName)
{
    return QString::fromLatin1(kIconPrefix) + baseName + QStringLiteral(".png");
}

QString WeatherService::resolveIconName(const QString &weaImg, const QString &weaText)
{
    static const QList<QPair<QString, QString>> textRules = {
        {QStringLiteral("特大暴雨"), QStringLiteral("TeDaBaoYu")},
        {QStringLiteral("大暴雨"), QStringLiteral("DaBaoYu")},
        {QStringLiteral("暴雨"), QStringLiteral("BaoYu")},
        {QStringLiteral("大到暴雪"), QStringLiteral("DaDaoBaoXue")},
        {QStringLiteral("暴雪"), QStringLiteral("BaoXue")},
        {QStringLiteral("大到暴雨"), QStringLiteral("DaDaoBaoYu")},
        {QStringLiteral("中到大雪"), QStringLiteral("ZhongDaoDaXue")},
        {QStringLiteral("中到大雨"), QStringLiteral("ZhongDaoDaYu")},
        {QStringLiteral("小到中雪"), QStringLiteral("XiaoDaoZhongXue")},
        {QStringLiteral("小到中雨"), QStringLiteral("XiaoDaoZhongYu")},
        {QStringLiteral("雷阵雨伴有冰雹"), QStringLiteral("LeiZhenYuBanYouBingBao")},
        {QStringLiteral("雷阵雨"), QStringLiteral("LeiZhenYu")},
        {QStringLiteral("强沙尘暴"), QStringLiteral("QiangShaChenBao")},
        {QStringLiteral("沙尘暴"), QStringLiteral("ShaChenBao")},
        {QStringLiteral("雨夹雪"), QStringLiteral("YuJiaXue")},
        {QStringLiteral("阵雪"), QStringLiteral("ZhenXue")},
        {QStringLiteral("阵雨"), QStringLiteral("ZhenYu")},
        {QStringLiteral("浮尘"), QStringLiteral("FuChen")},
        {QStringLiteral("扬沙"), QStringLiteral("YangSha")},
        {QStringLiteral("霾"), QStringLiteral("Mai")},
        {QStringLiteral("冻雨"), QStringLiteral("DongYu")},
        {QStringLiteral("多云"), QStringLiteral("DuoYun")},
        {QStringLiteral("中雪"), QStringLiteral("ZhongXue")},
        {QStringLiteral("大雪"), QStringLiteral("DaXue")},
        {QStringLiteral("小雪"), QStringLiteral("XiaoXue")},
        {QStringLiteral("中雨"), QStringLiteral("ZhongYu")},
        {QStringLiteral("大雨"), QStringLiteral("DaYu")},
        {QStringLiteral("小雨"), QStringLiteral("XiaoYu")},
        {QStringLiteral("阴"), QStringLiteral("Yin")},
        {QStringLiteral("雾"), QStringLiteral("Wu")},
        {QStringLiteral("雪"), QStringLiteral("Xue")},
        {QStringLiteral("雨"), QStringLiteral("Yu")},
        {QStringLiteral("晴"), QStringLiteral("Qing")},
    };

    for (const auto &rule : textRules) {
        if (weaText.contains(rule.first))
            return rule.second;
    }

    static const QHash<QString, QString> imgMap = {
        {QStringLiteral("qing"), QStringLiteral("Qing")},
        {QStringLiteral("yin"), QStringLiteral("Yin")},
        {QStringLiteral("yun"), QStringLiteral("DuoYun")},
        {QStringLiteral("yu"), QStringLiteral("Yu")},
        {QStringLiteral("xue"), QStringLiteral("Xue")},
        {QStringLiteral("wu"), QStringLiteral("Wu")},
        {QStringLiteral("lei"), QStringLiteral("LeiZhenYu")},
        {QStringLiteral("shachen"), QStringLiteral("ShaChenBao")},
        {QStringLiteral("bingbao"), QStringLiteral("LeiZhenYuBanYouBingBao")},
    };

    return imgMap.value(weaImg, QStringLiteral("undefined"));
}

WeatherService::WeatherService(QObject *parent)
    : QObject(parent)
    , m_nam(new QNetworkAccessManager(this))
    , m_displayCity(m_city)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(1800000);
    connect(m_timer, &QTimer::timeout, this, &WeatherService::refresh);
    m_iconUrl = iconPath(QStringLiteral("undefined"));
}

QString WeatherService::iconForWeather(const QString &weaImg, const QString &weaText) const
{
    return iconPath(resolveIconName(weaImg, weaText));
}

void WeatherService::setApiCredentials(const QString &appId, const QString &appSecret)
{
    m_appId = appId;
    m_appSecret = appSecret;
}

void WeatherService::setCity(const QString &city)
{
    m_city = city;
    m_displayCity = city;
    m_triedFallbackCity = false;
}

void WeatherService::refresh()
{
    if (!m_timer->isActive())
        m_timer->start();
    m_displayCity = m_city;
    m_triedFallbackCity = false;
    startRequest(m_city);
}

void WeatherService::beginFetch()
{
    m_fetching = true;
    m_fetchSettled = false;
    emit fetchingChanged();
    emit fetchSettledChanged();
}

void WeatherService::markFetchSettled()
{
    if (!m_fetching && m_fetchSettled)
        return;
    m_fetching = false;
    m_fetchSettled = true;
    emit fetchingChanged();
    emit fetchSettledChanged();
}

void WeatherService::startRequest(const QString &cityQuery)
{
    beginFetch();

    if (m_appId.isEmpty()) {
        m_lastError = QStringLiteral("未配置天气 appid");
        m_condition = QStringLiteral("请配置天气 API");
        m_temp = QStringLiteral("--");
        m_tempHigh = QStringLiteral("--");
        m_tempLow = QStringLiteral("--");
        m_humidity = QStringLiteral("--");
        m_forecast.clear();
        m_ready = false;
        emit weatherUpdated();
        emit fetchError(m_lastError);
        markFetchSettled();
        return;
    }

    QUrl url(QStringLiteral("https://v1.yiketianqi.com/api"));
    QUrlQuery q;
    q.addQueryItem(QStringLiteral("unescape"), QStringLiteral("1"));
    q.addQueryItem(QStringLiteral("version"), QStringLiteral("v9"));
    q.addQueryItem(QStringLiteral("hours"), QStringLiteral("no"));
    q.addQueryItem(QStringLiteral("index"), QStringLiteral("no"));
    q.addQueryItem(QStringLiteral("appid"), m_appId);
    q.addQueryItem(QStringLiteral("appsecret"), m_appSecret);
    q.addQueryItem(QStringLiteral("city"), cityQuery);
    url.setQuery(q);

    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("SmartHomePanel/1.0"));

    auto *reply = m_nam->get(req);
    reply->setProperty("cityQuery", cityQuery);
    connect(reply, &QNetworkReply::finished, this, &WeatherService::onFinished);
}

void WeatherService::onFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply)
        return;
    const QString cityQuery = reply->property("cityQuery").toString();
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        m_lastError = reply->errorString();
        m_ready = false;
        emit weatherUpdated();
        emit fetchError(m_lastError);
        markFetchSettled();
        return;
    }

    const QByteArray raw = reply->readAll();
    const QJsonObject root = QJsonDocument::fromJson(raw).object();

    if (root.contains(QStringLiteral("errcode"))) {
        const QString err = root.value(QStringLiteral("errmsg")).toString(
            QStringLiteral("errcode %1").arg(root.value(QStringLiteral("errcode")).toInt()));
        m_lastError = err;
        m_ready = false;
        emit weatherUpdated();
        emit fetchError(m_lastError);
        markFetchSettled();
        return;
    }

    const QJsonArray days = root.value(QStringLiteral("data")).toArray();
    if (days.isEmpty()) {
        m_lastError = QStringLiteral("天气数据为空");
        m_ready = false;
        emit weatherUpdated();
        emit fetchError(m_lastError);
        markFetchSettled();
        return;
    }

    m_lastError.clear();
    m_city = m_displayCity;
    if (root.contains(QStringLiteral("city")))
        m_city = root.value(QStringLiteral("city")).toString(m_displayCity);

    const QJsonObject today = days.at(0).toObject();
    const QString wea = today.value(QStringLiteral("wea")).toString();
    const QString weaImg = today.value(QStringLiteral("wea_img")).toString();
    m_condition = wea;
    m_temp = today.value(QStringLiteral("tem")).toString();
    m_tempHigh = today.value(QStringLiteral("tem1")).toString();
    m_tempLow = today.value(QStringLiteral("tem2")).toString();
    m_humidity = today.value(QStringLiteral("humidity")).toString();
    m_iconUrl = iconForWeather(weaImg, wea);

    m_forecast.clear();
    const int count = qMin(6, days.size());
    for (int i = 0; i < count; ++i) {
        const QJsonObject day = days.at(i).toObject();
        const QString dayWea = day.value(QStringLiteral("wea")).toString();
        const QString dayImg = day.value(QStringLiteral("wea_img")).toString();
        const QString dateStr = day.value(QStringLiteral("date")).toString();
        QString dateLabel = dateStr;
        const QDate d = QDate::fromString(dateStr, Qt::ISODate);
        if (d.isValid())
            dateLabel = QStringLiteral("%1/%2").arg(d.month()).arg(d.day());

        QVariantMap item;
        QString weekLabel = day.value(QStringLiteral("week")).toString();
        if (i == 0)
            weekLabel = QStringLiteral("今天");
        item.insert(QStringLiteral("week"), weekLabel);
        item.insert(QStringLiteral("date"), dateStr);
        item.insert(QStringLiteral("dateLabel"), dateLabel);
        item.insert(QStringLiteral("condition"), dayWea);
        item.insert(QStringLiteral("tempHigh"), day.value(QStringLiteral("tem1")).toString());
        item.insert(QStringLiteral("tempLow"), day.value(QStringLiteral("tem2")).toString());
        item.insert(QStringLiteral("iconUrl"), iconForWeather(dayImg, dayWea));
        m_forecast.append(item);
    }

    m_ready = true;
    emit weatherUpdated();
    markFetchSettled();
}
