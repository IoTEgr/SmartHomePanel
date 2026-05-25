pragma ComponentBehavior: Bound

import QtQuick
import QtMultimedia
import SmartHomePanel

/** 全局 RTSP 单路流：延后预连，进监控页绑定画面，离开暂停 */
Item {
    id: ctrl

    property bool paused: true
    property int playMode: 0
    readonly property int playerError: streamPlayer.error

    readonly property string rtspUrl: CameraService.count > 0
            ? CameraService.rtspUrlAt(0) : ""

    readonly property bool hasVideo: streamPlayer.playbackState === MediaPlayer.PlayingState
            && (streamPlayer.mediaStatus === MediaPlayer.BufferedMedia
                || streamPlayer.mediaStatus === MediaPlayer.BufferingMedia)

    readonly property bool isLive: !paused && rtspUrl.length > 0

    function mediaStateName(st) {
        switch (st) {
        case MediaPlayer.NoMedia: return "NoMedia"
        case MediaPlayer.LoadingMedia: return "Loading"
        case MediaPlayer.LoadedMedia: return "Loaded"
        case MediaPlayer.BufferingMedia: return "Buffering"
        case MediaPlayer.BufferedMedia: return "Buffered"
        case MediaPlayer.EndOfMedia: return "End"
        case MediaPlayer.InvalidMedia: return "Invalid"
        default: return "?"
        }
    }

    function playbackName(ps) {
        switch (ps) {
        case MediaPlayer.StoppedState: return "Stopped"
        case MediaPlayer.PlayingState: return "Playing"
        case MediaPlayer.PausedState: return "Paused"
        default: return "?"
        }
    }

    function pipelineSource(url) {
        // queue 缓冲 + 略增 latency，减轻 bcm2835 驱动在流头 SPS 重协商时丢帧（见 pi-hwdecode.md）
        return "gstreamer-pipeline:rtspsrc location=" + url
                + " latency=200 protocols=tcp ! rtph264depay ! h264parse config-interval=-1 ! "
                + "queue max-size-buffers=4 leaky=downstream ! v4l2h264dec ! "
                + "queue max-size-buffers=4 ! videoconvert"
    }

    function logCam(msg) {
        const name = CameraService.count > 0 ? CameraService.nameAt(0) : "RTSP"
        LogService.info("[监控·" + name + "] " + msg)
    }

    function setDisplayOutput(output) {
        streamPlayer.videoOutput = output ? output : streamVideo
    }

    function startStream() {
        if (!rtspUrl.length) {
            streamPlayer.stop()
            return
        }
        const src = playMode === 0 ? rtspUrl : pipelineSource(rtspUrl)
        const cur = streamPlayer.source.toString()
        if (cur === src && streamPlayer.playbackState === MediaPlayer.PlayingState)
            return
        logCam("后台拉流 mode=" + playMode + " " + src)
        if (cur !== src) {
            streamPlayer.stop()
            streamPlayer.source = src
        }
        if (streamPlayer.playbackState !== MediaPlayer.PlayingState)
            streamPlayer.play()
    }

    function pauseStream() {
        if (streamPlayer.playbackState === MediaPlayer.PlayingState)
            streamPlayer.pause()
        logCam("暂停拉流")
    }

    AudioOutput {
        id: streamAudio
        muted: true
        volume: 0
    }

    MediaPlayer {
        id: streamPlayer
        audioOutput: streamAudio
        videoOutput: streamVideo
        autoPlay: false
        loops: MediaPlayer.Infinite

        onMediaStatusChanged: function (st) {
            ctrl.logCam("媒体 " + ctrl.mediaStateName(st))
            if (!ctrl.paused && ctrl.rtspUrl.length > 0 && st === MediaPlayer.BufferedMedia
                    && playbackState !== MediaPlayer.PlayingState)
                play()
        }
        onPlaybackStateChanged: function (ps) {
            ctrl.logCam("播放 " + ctrl.playbackName(ps))
        }
        onErrorOccurred: function (err, msg) {
            LogService.error("[监控] " + err + ": " + msg)
            if (!ctrl.paused && ctrl.rtspUrl.length > 0) {
                if (ctrl.playMode < 1) {
                    ctrl.playMode = 1
                    ctrl.logCam("改用 gstreamer-pipeline 重试")
                    ctrl.startStream()
                } else {
                    retryTimer.start()
                }
            }
        }
    }

    VideoOutput {
        id: streamVideo
        width: 64
        height: 36
        visible: false
        fillMode: VideoOutput.PreserveAspectCrop
    }

    Timer {
        id: retryTimer
        interval: 5000
        repeat: false
        onTriggered: {
            ctrl.playMode = 0
            ctrl.startStream()
        }
    }

    function beginPreload() {
        paused = false
        startStream()
        LogService.info("摄像头: 后台预连接已启动")
    }
}
