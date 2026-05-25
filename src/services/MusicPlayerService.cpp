#include "MusicPlayerService.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QUrlQuery>
#include <QTimer>
#include <QDebug>
#include <cmath>

static const char kJamendoClientId[] = "f6f74b03";

MusicPlayerService::MusicPlayerService(QObject *parent)
    : QObject(parent)
    , m_nam(new QNetworkAccessManager(this))
{
    m_fetchRetryTimer = new QTimer(this);
    m_fetchRetryTimer->setSingleShot(true);
    connect(m_fetchRetryTimer, &QTimer::timeout, this, &MusicPlayerService::fetchJamendoPopular);
    m_status = QStringLiteral("待加载");
}

void MusicPlayerService::ensurePlayer()
{
    if (m_player)
        return;

    m_player = new QMediaPlayer(this);
    m_audio = new QAudioOutput(this);
    m_audio->setVolume(0.88);

    const QAudioDevice dev = QMediaDevices::defaultAudioOutput();
    if (!dev.isNull()) {
        m_audio->setDevice(dev);
        qInfo() << "[Music] 音频输出:" << dev.description();
    } else {
        qWarning() << "[Music] 未找到默认音频输出设备";
    }

    m_player->setAudioOutput(m_audio);
    m_player->setPlaybackRate(1.0);

    connect(m_player, &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState ps) {
        if (ps == QMediaPlayer::PlayingState && m_userWantsPlay && m_index != m_lastNowPlayingIndex) {
            m_lastNowPlayingIndex = m_index;
            emit nowPlaying();
        }
        if (ps == QMediaPlayer::StoppedState)
            m_lastNowPlayingIndex = -1;
    });
    connect(m_player, &QMediaPlayer::positionChanged, this, &MusicPlayerService::positionChanged);
    connect(m_player, &QMediaPlayer::durationChanged, this, &MusicPlayerService::durationChanged);
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus s) {
        if (m_pendingPlay
            && (s == QMediaPlayer::LoadedMedia || s == QMediaPlayer::BufferedMedia)
            && m_player->playbackState() != QMediaPlayer::PlayingState) {
            m_playRetryCount = 0;
            m_player->play();
            m_pendingPlay = false;
            m_status = QStringLiteral("正在播放");
            emit statusChanged();
        }
    });
    connect(m_player, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &msg) {
        qWarning() << "[Music] 播放失败:" << msg;
        if (m_userWantsPlay && m_playRetryCount < 2) {
            schedulePlayRetry();
            return;
        }
        m_userWantsPlay = false;
        m_pendingPlay = false;
        emit userWantsPlayChanged();
        m_status = QStringLiteral("播放失败: %1").arg(msg);
        emit statusChanged();
        emit playingChanged();
    });
}

void MusicPlayerService::schedulePlayRetry()
{
    m_playRetryCount++;
    m_status = QStringLiteral("播放重试 (%1/2)…").arg(m_playRetryCount);
    emit statusChanged();
    QTimer::singleShot(900, this, [this]() {
        if (!m_userWantsPlay)
            return;
        bindPlayerSource();
        tryStartPlayback();
    });
}

void MusicPlayerService::updateNeedsRefresh()
{
    const bool need = m_fetchFailed && !m_ready && !m_loading;
    if (m_needsRefresh == need)
        return;
    m_needsRefresh = need;
    emit needsRefreshChanged();
}

void MusicPlayerService::markPlaylistFetchSettled()
{
    if (m_playlistFetchSettled)
        return;
    m_playlistFetchSettled = true;
    emit playlistFetchSettledChanged();
}

void MusicPlayerService::scheduleFetchRetry()
{
    if (m_fetchAttempt >= kMaxFetchAttempts) {
        m_status = QStringLiteral("加载失败，请点击刷新重试");
        emit statusChanged();
        updateNeedsRefresh();
        markPlaylistFetchSettled();
        return;
    }

    const int delays[] = {2000, 5000, 10000, 20000};
    const int delay = delays[qMin(m_fetchAttempt, 3)];
    m_status = QStringLiteral("加载失败，%1 秒后重试 (%2/%3)")
                   .arg(delay / 1000)
                   .arg(m_fetchAttempt + 1)
                   .arg(kMaxFetchAttempts);
    emit statusChanged();
    updateNeedsRefresh();
    m_fetchRetryTimer->start(delay);
}

QString MusicPlayerService::formatTime(double sec)
{
    if (sec < 0 || !std::isfinite(sec))
        return QStringLiteral("0:00");
    const int total = static_cast<int>(sec);
    const int m = total / 60;
    const int s = total % 60;
    return QStringLiteral("%1:%2").arg(m).arg(s, 2, 10, QChar('0'));
}

QString MusicPlayerService::title() const
{
    if (m_loading)
        return QStringLiteral("加载中…");
    if (m_needsRefresh && m_playlist.isEmpty())
        return QStringLiteral("音乐未加载");
    if (m_index < 0 || m_index >= m_playlist.size())
        return QStringLiteral("—");
    return m_playlist.at(m_index).title;
}

QString MusicPlayerService::artist() const
{
    if (m_index < 0 || m_index >= m_playlist.size())
        return QString();
    return m_playlist.at(m_index).artist;
}

bool MusicPlayerService::playing() const
{
    return m_userWantsPlay;
}

double MusicPlayerService::position() const
{
    return m_player ? m_player->position() / 1000.0 : 0;
}

double MusicPlayerService::duration() const
{
    // 换歌后 GStreamer 的 duration 会短暂仍是上一首，优先用 Jamendo 元数据
    if (m_trackDurationSec > 0.5)
        return m_trackDurationSec;
    const double playerDur = m_player ? m_player->duration() / 1000.0 : 0;
    return playerDur > 0.5 ? playerDur : 0;
}

QString MusicPlayerService::durationText() const
{
    return formatTime(duration());
}

QString MusicPlayerService::positionText() const
{
    return formatTime(position()) + QStringLiteral(" / ") + durationText();
}

void MusicPlayerService::refreshPlaylist()
{
    ensurePlayer();
    m_fetchAttempt = 0;
    m_fetchRetryTimer->stop();
    fetchJamendoPopular();
}

void MusicPlayerService::fetchJamendoPopular()
{
    if (m_loading)
        return;

    m_loading = true;
    m_ready = false;
    m_fetchFailed = false;
    m_playlistFetchSettled = false;
    emit loadingChanged();
    emit titleChanged();
    emit readyChanged();
    emit playlistFetchSettledChanged();
    updateNeedsRefresh();

    m_status = m_fetchAttempt > 0
                   ? QStringLiteral("正在重试加载 Jamendo (%1/%2)…")
                         .arg(m_fetchAttempt + 1)
                         .arg(kMaxFetchAttempts)
                   : QStringLiteral("正在加载 Jamendo 热门…");
    emit statusChanged();

    QUrl url(QStringLiteral("https://api.jamendo.com/v3.0/tracks"));
    QUrlQuery q;
    q.addQueryItem(QStringLiteral("client_id"), QString::fromLatin1(kJamendoClientId));
    q.addQueryItem(QStringLiteral("format"), QStringLiteral("json"));
    q.addQueryItem(QStringLiteral("limit"), QStringLiteral("40"));
    q.addQueryItem(QStringLiteral("order"), QStringLiteral("popularity_total"));
    q.addQueryItem(QStringLiteral("imagesize"), QStringLiteral("200"));
    q.addQueryItem(QStringLiteral("audioformat"), QStringLiteral("mp32"));
    url.setQuery(q);

    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("SmartHomePanel/1.0"));

    QNetworkReply *reply = m_nam->get(req);
    connect(reply, &QNetworkReply::finished, this, &MusicPlayerService::onJamendoFinished);
}

void MusicPlayerService::onJamendoFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply)
        return;
    reply->deleteLater();

    m_loading = false;
    emit loadingChanged();
    emit titleChanged();

    auto fail = [this](const QString &msg) {
        m_fetchAttempt++;
        m_fetchFailed = true;
        m_status = msg;
        qWarning() << "[Music]" << msg;
        emit statusChanged();
        updateNeedsRefresh();
        scheduleFetchRetry();
    };

    if (reply->error() != QNetworkReply::NoError) {
        fail(QStringLiteral("Jamendo: %1").arg(reply->errorString()));
        return;
    }

    const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    const QJsonObject headers = root.value(QStringLiteral("headers")).toObject();
    if (headers.value(QStringLiteral("status")).toString() != QStringLiteral("success")) {
        const QString err = headers.value(QStringLiteral("error_message")).toString(
            QStringLiteral("Jamendo 请求失败"));
        fail(QStringLiteral("Jamendo: %1").arg(err));
        return;
    }

    m_playlist.clear();
    const QJsonArray results = root.value(QStringLiteral("results")).toArray();
    for (const QJsonValue &v : results) {
        const QJsonObject o = v.toObject();
        const QString audio = o.value(QStringLiteral("audio")).toString();
        if (audio.isEmpty())
            continue;

        Track t;
        t.audioUrl = audio;
        t.title = o.value(QStringLiteral("name")).toString();
        t.artist = o.value(QStringLiteral("artist_name")).toString();
        t.durationSec = o.value(QStringLiteral("duration")).toInt();
        t.coverUrl = o.value(QStringLiteral("album_image")).toString();
        if (t.coverUrl.isEmpty())
            t.coverUrl = o.value(QStringLiteral("image")).toString();
        if (t.title.isEmpty())
            t.title = QStringLiteral("未知曲目");
        m_playlist.append(t);
    }

    emit playlistChanged();

    if (m_playlist.isEmpty()) {
        fail(QStringLiteral("未获取到可播放曲目"));
        return;
    }

    m_fetchAttempt = 0;
    m_fetchFailed = false;
    m_fetchRetryTimer->stop();
    m_ready = true;
    emit readyChanged();
    updateNeedsRefresh();

    m_status = QStringLiteral("已加载 %1 首，点击播放").arg(m_playlist.size());
    emit statusChanged();

    m_userWantsPlay = false;
    emit userWantsPlayChanged();
    emit playingChanged();
    applyTrackIndex(0);
    // 首曲就位后再通知「音乐后台完成」，摄像头排在最后
    QTimer::singleShot(0, this, &MusicPlayerService::markPlaylistFetchSettled);
}

void MusicPlayerService::applyTrackIndex(int index)
{
    if (index < 0 || index >= m_playlist.size())
        return;

    m_index = index;
    const Track &t = m_playlist.at(index);
    m_coverUrl = t.coverUrl;
    m_trackDurationSec = t.durationSec;

    emit trackChanged();
    emit titleChanged();
    emit durationChanged();
    emit positionChanged();
}

void MusicPlayerService::bindPlayerSource()
{
    if (!m_player || m_index < 0 || m_index >= m_playlist.size())
        return;

    const QString audio = m_playlist.at(m_index).audioUrl;
    if (audio.isEmpty())
        return;

    const QUrl url(audio);
    if (m_player->source() == url
        && m_player->mediaStatus() != QMediaPlayer::NoMedia
        && m_player->mediaStatus() != QMediaPlayer::InvalidMedia) {
        return;
    }

    m_pendingPlay = m_userWantsPlay;
    if (m_player->playbackState() == QMediaPlayer::PlayingState)
        m_player->pause();
    m_player->setSource(url);
    emit durationChanged();
}

void MusicPlayerService::loadTrack(int index, bool bindSource)
{
    applyTrackIndex(index);
    if (bindSource)
        bindPlayerSource();
}

void MusicPlayerService::tryStartPlayback()
{
    if (!m_player || !m_ready)
        return;

    const auto st = m_player->mediaStatus();
    if (st == QMediaPlayer::LoadedMedia || st == QMediaPlayer::BufferedMedia) {
        m_player->play();
        m_pendingPlay = false;
    } else {
        m_pendingPlay = true;
    }
}

void MusicPlayerService::play()
{
    ensurePlayer();
    if (m_index < 0 && !m_playlist.isEmpty())
        applyTrackIndex(0);
    if (!m_player || !m_ready)
        return;

    if (!m_userWantsPlay) {
        m_userWantsPlay = true;
        emit userWantsPlayChanged();
        emit playingChanged();
    }
    m_playRetryCount = 0;
    bindPlayerSource();
    tryStartPlayback();
}

void MusicPlayerService::pause()
{
    m_pendingPlay = false;
    if (m_userWantsPlay) {
        m_userWantsPlay = false;
        emit userWantsPlayChanged();
        emit playingChanged();
    }
    if (m_player)
        m_player->pause();
}

void MusicPlayerService::toggle()
{
    if (m_userWantsPlay)
        pause();
    else
        play();
}

void MusicPlayerService::next()
{
    if (m_playlist.isEmpty())
        return;
    ensurePlayer();
    const bool resume = m_userWantsPlay
            || (m_player && m_player->playbackState() == QMediaPlayer::PlayingState);
    switchToTrack((m_index + 1) % m_playlist.size());
    if (resume)
        play();
}

void MusicPlayerService::previous()
{
    if (m_playlist.isEmpty())
        return;
    ensurePlayer();
    const bool resume = m_userWantsPlay
            || (m_player && m_player->playbackState() == QMediaPlayer::PlayingState);
    switchToTrack((m_index - 1 + m_playlist.size()) % m_playlist.size());
    if (resume)
        play();
}

void MusicPlayerService::switchToTrack(int index)
{
    applyTrackIndex(index);
    bindPlayerSource();
    if (!m_userWantsPlay && m_player && m_player->playbackState() == QMediaPlayer::PlayingState)
        m_player->pause();
}

void MusicPlayerService::setPosition(double sec)
{
    ensurePlayer();
    if (m_player)
        m_player->setPosition(static_cast<qint64>(sec * 1000));
}
