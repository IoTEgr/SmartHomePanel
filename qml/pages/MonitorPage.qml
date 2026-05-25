pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtMultimedia
import SmartHomePanel

Item {
    id: monitorPage
    anchors.fill: parent

    property bool pageActive: false
    property CameraStreamController streamCtrl: null
    property bool _streamStarted: false
    property Item anchorVideoSlot: null
    property bool fullscreen: CameraService.fullscreenIndex >= 0
    property bool _everShown: false
    property int anchorSyncTick: 0

    readonly property real tileWidth: Math.max(
        100,
        Math.floor((monitorScroll.width - Theme.gutter * 4) / 3))
    readonly property real videoTopInset: Theme.monitorVideoTopInset
    readonly property real videoSideInset: Theme.monitorVideoSideInset
    readonly property real videoInnerWidth: Math.max(80, tileWidth - videoSideInset * 2)
    readonly property real videoHeight: Math.round(videoInnerWidth * 9 / 16)
    readonly property real labelHeight: Theme.monitorLabelHeight
    readonly property real tileHeight: videoTopInset + videoHeight + labelHeight
    readonly property real cellWidth: tileWidth + Theme.monitorTileShadowPad * 2
    readonly property real cellHeight: tileHeight + Theme.monitorTileShadowPad * 2

    readonly property int activeIndex: {
        if (CameraService.count <= 0)
            return -1
        if (fullscreen && CameraService.fullscreenIndex >= 0)
            return CameraService.fullscreenIndex
        return 0
    }

    readonly property bool streamHasVideo: streamCtrl ? streamCtrl.hasVideo : false
    readonly property int streamError: streamCtrl ? streamCtrl.playerError : 0

    readonly property bool tileLayoutReady: !fullscreen && anchorVideoSlot
            && anchorVideoSlot.width > 8 && tileVideoRect.width > 8 && tileVideoRect.height > 8

    readonly property rect tileVideoRect: {
        if (fullscreen || !anchorVideoSlot || anchorVideoSlot.width <= 0)
            return Qt.rect(0, 0, 0, 0)
        const p = anchorVideoSlot.mapToItem(monitorPage, 0, 0)
        return Qt.rect(p.x, p.y, anchorVideoSlot.width, anchorVideoSlot.height)
    }

    function relayoutVideoAnchor() {
        anchorVideoSlot = null
        anchorSyncTick++
    }

    function attachDisplayOutput() {
        if (!streamCtrl)
            return
        streamCtrl.setDisplayOutput(pageActive ? displayVideo : null)
    }

    onPageActiveChanged: {
        if (!streamCtrl)
            return
        if (pageActive) {
            _everShown = true
            if (!_streamStarted) {
                _streamStarted = true
                streamCtrl.beginPreload()
                LogService.info("监控: 进入页面，开始拉流")
            }
            streamCtrl.paused = false
            attachDisplayOutput()
            anchorRelayoutTimer.restart()
        } else if (_everShown) {
            streamCtrl.paused = true
            attachDisplayOutput()
            LogService.info("监控: 页面隐藏，暂停拉流")
            if (CameraService.fullscreenIndex >= 0)
                CameraService.fullscreenIndex = -1
        }
    }

    Component.onCompleted: attachDisplayOutput()

    Timer {
        id: anchorRelayoutTimer
        interval: 50
        repeat: true
        property int pass: 0
        onTriggered: {
            relayoutVideoAnchor()
            pass++
            if (pass >= 8)
                stop()
        }
        onRunningChanged: if (running)
            pass = 0
    }

    onWidthChanged: if (pageActive) anchorRelayoutTimer.restart()

    Rectangle {
        anchors.fill: parent
        color: "#000000"
        visible: fullscreen
        z: 14
    }

    Item {
        id: videoFrame
        z: fullscreen ? 20 : 6
        visible: streamCtrl && streamCtrl.isLive
                && (fullscreen || monitorPage.tileLayoutReady)

        x: fullscreen ? 0 : tileVideoRect.x
        y: fullscreen ? 0 : tileVideoRect.y
        width: fullscreen ? monitorPage.width : tileVideoRect.width
        height: fullscreen ? monitorPage.height : tileVideoRect.height

        property int cornerRadius: fullscreen ? 0 : Math.max(8, Theme.cardRadius - 4)

        Rectangle {
            id: videoSurface
            anchors.fill: parent
            color: "#000000"
            topLeftRadius: videoFrame.cornerRadius
            topRightRadius: videoFrame.cornerRadius
            bottomLeftRadius: 0
            bottomRightRadius: 0
            clip: true

            VideoOutput {
                id: displayVideo
                anchors.fill: parent
                fillMode: VideoOutput.PreserveAspectCrop
            }
        }

        TapHandler {
            onTapped: {
                if (monitorPage.fullscreen)
                    CameraService.fullscreenIndex = -1
                else if (monitorPage.activeIndex >= 0)
                    CameraService.fullscreenIndex = monitorPage.activeIndex
            }
        }
    }

    ScrollView {
        id: monitorScroll
        anchors.fill: parent
        anchors.margins: Theme.gutter
        clip: true
        z: 2
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

        Item {
            id: scrollRoot
            width: Math.max(200, monitorScroll.width - Theme.gutter * 2)
            height: Math.max(
                cameraGrid.implicitHeight + Theme.monitorTileShadowPad * 2,
                monitorScroll.height - Theme.gutter * 2)

            Item {
                id: gridHost
                width: scrollRoot.width
                height: cameraGrid.implicitHeight + Theme.monitorTileShadowPad * 2

            GridLayout {
                id: cameraGrid
                x: Theme.monitorTileShadowPad
                y: Theme.monitorTileShadowPad
                width: gridHost.width - Theme.monitorTileShadowPad * 2
                columns: 3
                columnSpacing: Theme.gutter
                rowSpacing: Theme.gutter

            Repeater {
                model: CameraService
                delegate: Item {
                    id: cell
                    required property int index
                    required property string name
                    required property string ip
                    required property string rtspUrl

                    Layout.preferredWidth: monitorPage.cellWidth
                    Layout.preferredHeight: monitorPage.cellHeight
                    Layout.maximumWidth: monitorPage.cellWidth

                    CameraThumbnail {
                        id: thumb
                        anchors.centerIn: parent
                        width: monitorPage.tileWidth
                        height: monitorPage.tileHeight
                        cameraIndex: index
                        cameraName: name
                        cameraIp: ip
                        rtspUrl: rtspUrl
                        isFullscreen: CameraService.fullscreenIndex === index
                        connecting: index === monitorPage.activeIndex && monitorPage.streamCtrl
                                && !monitorPage.streamHasVideo
                                && monitorPage.streamError === MediaPlayer.NoError
                        hasVideo: index === monitorPage.activeIndex && monitorPage.streamHasVideo
                        playError: index === monitorPage.activeIndex
                                && monitorPage.streamError !== MediaPlayer.NoError
                    }

                    onWidthChanged: updateAnchor()
                    onHeightChanged: updateAnchor()
                    Component.onCompleted: updateAnchor()

                    Connections {
                        target: monitorPage
                        function onAnchorSyncTickChanged() {
                            cell.updateAnchor()
                        }
                        function onPageActiveChanged() {
                            if (monitorPage.pageActive)
                                Qt.callLater(cell.updateAnchor)
                        }
                        function onActiveIndexChanged() {
                            cell.updateAnchor()
                        }
                    }

                    function updateAnchor() {
                        if (index === monitorPage.activeIndex && thumb.videoSlotItem.width > 0)
                            monitorPage.anchorVideoSlot = thumb.videoSlotItem
                    }
                }
            }
            }
            }
        }
    }

    Rectangle {
        width: 52
        height: 52
        radius: 26
        color: Theme.accent
        anchors.right: parent.right
        anchors.rightMargin: 20
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 16
        z: 25
        visible: !fullscreen
        Text { anchors.centerIn: parent; text: "+"; font.pixelSize: 26; color: "white" }
        MouseArea {
            anchors.fill: parent
            onClicked: addDlg.open()
        }
    }

    AddCameraDialog { id: addDlg }
}
