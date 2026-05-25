#ifndef MUSICPLAYERSERVICE_H
#define MUSICPLAYERSERVICE_H

#include <QObject>

class QMediaPlayer;
class QAudioOutput;
class QNetworkAccessManager;
class QNetworkReply;
class QTimer;

/** Jamendo 热门曲目在线播放 */
class MusicPlayerService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ artist NOTIFY trackChanged)
    Q_PROPERTY(bool playing READ playing NOTIFY playingChanged)
    Q_PROPERTY(bool userWantsPlay READ userWantsPlay NOTIFY userWantsPlayChanged)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY trackChanged)
    Q_PROPERTY(int trackCount READ trackCount NOTIFY playlistChanged)
    Q_PROPERTY(double position READ position NOTIFY positionChanged)
    Q_PROPERTY(double duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(QString durationText READ durationText NOTIFY trackChanged)
    Q_PROPERTY(QString positionText READ positionText NOTIFY positionChanged)
    Q_PROPERTY(QString coverUrl READ coverUrl NOTIFY trackChanged)
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(bool needsRefresh READ needsRefresh NOTIFY needsRefreshChanged)
    Q_PROPERTY(bool playlistFetchSettled READ playlistFetchSettled NOTIFY playlistFetchSettledChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit MusicPlayerService(QObject *parent = nullptr);

    QString title() const;
    QString artist() const;
    bool playing() const;
    bool userWantsPlay() const { return m_userWantsPlay; }
    int currentIndex() const { return m_index; }
    int trackCount() const { return m_playlist.size(); }
    double position() const;
    double duration() const;
    QString durationText() const;
    QString positionText() const;
    QString coverUrl() const { return m_coverUrl; }
    bool ready() const { return m_ready; }
    bool loading() const { return m_loading; }
    bool needsRefresh() const { return m_needsRefresh; }
    bool playlistFetchSettled() const { return m_playlistFetchSettled; }
    QString status() const { return m_status; }

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void toggle();
    Q_INVOKABLE void next();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void setPosition(double sec);
    Q_INVOKABLE void refreshPlaylist();

signals:
    void trackChanged();
    void titleChanged();
    void playingChanged();
    void userWantsPlayChanged();
    void positionChanged();
    void durationChanged();
    void playlistChanged();
    void readyChanged();
    void loadingChanged();
    void needsRefreshChanged();
    void playlistFetchSettledChanged();
    void statusChanged();
    /** 真正开始出声时发一次（用于日志，避免刷屏） */
    void nowPlaying();

private:
    void ensurePlayer();
    void fetchJamendoPopular();
    void scheduleFetchRetry();
    void onJamendoFinished();
    void applyTrackIndex(int index);
    void bindPlayerSource();
    void loadTrack(int index, bool bindSource = true);
    void switchToTrack(int index);
    void tryStartPlayback();
    void schedulePlayRetry();
    void updateNeedsRefresh();
    void markPlaylistFetchSettled();
    static QString formatTime(double sec);

    struct Track {
        QString audioUrl;
        QString title;
        QString artist;
        QString coverUrl;
        int durationSec = 0;
    };

    QNetworkAccessManager *m_nam = nullptr;
    QList<Track> m_playlist;
    int m_index = -1;
    double m_trackDurationSec = 0;
    QMediaPlayer *m_player = nullptr;
    QAudioOutput *m_audio = nullptr;
    QTimer *m_fetchRetryTimer = nullptr;
    QString m_coverUrl;
    QString m_status;
    bool m_ready = false;
    bool m_loading = false;
    bool m_needsRefresh = false;
    bool m_fetchFailed = false;
    bool m_playlistFetchSettled = false;
    bool m_userWantsPlay = false;
    bool m_pendingPlay = false;
    int m_playRetryCount = 0;
    int m_lastNowPlayingIndex = -1;
    int m_fetchAttempt = 0;
    static constexpr int kMaxFetchAttempts = 4;
};

#endif
