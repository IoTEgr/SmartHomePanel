pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

/** 监控卡片：白底圆角 + 阴影，顶留白 + 上画面下名称/IP */
CardContainer {
    id: root
    flat: false
    cardRadius: Theme.cardRadius
    cardColor: Theme.card
    shadowSpread: 10
    shadowOffsetY: 3

    property int cameraIndex: 0
    property string cameraName: ""
    property string cameraIp: ""
    property string rtspUrl: ""
    property bool isFullscreen: false
    property bool connecting: false
    property bool hasVideo: false
    property bool playError: false

    readonly property bool showOverlay: connecting || playError || !hasVideo

    /** 供 MonitorPage 定位视频叠加区域（仅画面区，不含顶留白） */
    property alias videoSlotItem: videoSlot

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // 顶留白：露出 CardContainer 白底与上圆角
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: Theme.monitorVideoTopInset
        }

        Item {
            id: videoSlot
            Layout.fillWidth: true
            Layout.leftMargin: Theme.monitorVideoSideInset
            Layout.rightMargin: Theme.monitorVideoSideInset
            Layout.preferredHeight: Math.max(60, Math.round(width * 9 / 16))
            clip: true

            readonly property real slotRadius: Math.max(6, Theme.cardRadius - 6)

            Rectangle {
                anchors.fill: parent
                color: "#1E2228"
                radius: videoSlot.slotRadius
            }

            Rectangle {
                anchors.fill: parent
                color: "#E8ECF2"
                visible: root.showOverlay && !root.isFullscreen
                z: 1
                radius: videoSlot.slotRadius

                Column {
                    anchors.centerIn: parent
                    spacing: 4
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: playError ? "拉流失败" : "连接中…"
                        color: Theme.textSecondary
                        font.pixelSize: 13
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: rtspUrl
                        color: Theme.textSecondary
                        font.pixelSize: 9
                        width: root.width - 12
                        horizontalAlignment: Text.AlignHCenter
                        elide: Text.ElideMiddle
                    }
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: Theme.monitorLabelHeight

            ColumnLayout {
                anchors.fill: parent
                anchors.leftMargin: 10
                anchors.rightMargin: 10
                anchors.topMargin: 8
                anchors.bottomMargin: 10
                spacing: 2

                Text {
                    text: cameraName
                    font.pixelSize: 14
                    font.bold: true
                    color: Theme.textPrimary
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                Text {
                    text: cameraIp
                    font.pixelSize: 11
                    color: Theme.textSecondary
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        z: 2
        enabled: !root.isFullscreen
        onClicked: CameraService.fullscreenIndex = root.cameraIndex
    }
}
