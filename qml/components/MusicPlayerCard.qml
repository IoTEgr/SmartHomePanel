pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import SmartHomePanel

CardContainer {
    id: root

    readonly property real coverSide: Math.min(
        (height - 20) * 0.48,
        (width - 24) * 0.42)

    ModernButton {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 6
        anchors.rightMargin: 6
        z: 10
        visible: MusicService.needsRefresh
        text: "刷新"
        tone: "primary"
        btnHeight: 30
        fontSize: 12
        implicitWidth: 56
        onClicked: MusicService.refreshPlaylist()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 6

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: coverSide
            spacing: 10

            Rectangle {
                Layout.preferredWidth: coverSide
                Layout.preferredHeight: coverSide
                Layout.alignment: Qt.AlignTop
                radius: 12
                color: "#EEF1F6"
                clip: true
                Image {
                    anchors.fill: parent
                    source: MusicService.coverUrl
                    fillMode: Image.PreserveAspectCrop
                    visible: MusicService.coverUrl.length > 0
                }
                UiIcon {
                    anchors.centerIn: parent
                    icon: "music"
                    iconSize: Math.round(coverSide * 0.38)
                    tint: Theme.textSecondary
                    visible: MusicService.coverUrl.length === 0
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter
                spacing: 4

                Text {
                    Layout.fillWidth: true
                    text: MusicService.title
                    font.pixelSize: 20
                    font.bold: true
                    color: Theme.textPrimary
                    elide: Text.ElideRight
                    maximumLineCount: 2
                    wrapMode: Text.Wrap
                }
                Text {
                    Layout.fillWidth: true
                    text: MusicService.artist
                    font.pixelSize: 14
                    color: Theme.textSecondary
                    elide: Text.ElideRight
                }
                Text {
                    Layout.fillWidth: true
                    text: MusicService.durationText
                    font.pixelSize: 12
                    color: Theme.textSecondary
                }
                Text {
                    Layout.fillWidth: true
                    visible: MusicService.status.length > 0
                            && (MusicService.loading || MusicService.needsRefresh
                                || MusicService.status.indexOf("失败") >= 0
                                || MusicService.status.indexOf("Jamendo") >= 0
                                || MusicService.status.indexOf("重试") >= 0)
                    text: MusicService.status
                    font.pixelSize: 10
                    color: MusicService.needsRefresh ? "#CC3300" : Theme.textSecondary
                    wrapMode: Text.WordWrap
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 20

            Rectangle {
                id: pipeTrack
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                height: 14
                radius: 7
                color: "#D8E2EE"
                border.color: "#B8C4D4"
                border.width: 1

                Rectangle {
                    width: Math.max(0, pipeTrack.width * (MusicService.duration > 0
                            ? MusicService.position / MusicService.duration : 0))
                    height: parent.height - 4
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 2
                    radius: 5
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0.0; color: "#5EB6FF" }
                        GradientStop { position: 1.0; color: Theme.accent }
                    }
                }
            }

            MouseArea {
                anchors.fill: parent
                onClicked: function (mouse) {
                    if (MusicService.duration <= 0)
                        return
                    const ratio = Math.max(0, Math.min(1, mouse.x / width))
                    MusicService.setPosition(ratio * MusicService.duration)
                }
            }
        }

        Text {
            Layout.fillWidth: true
            text: MusicService.positionText
            font.pixelSize: 11
            color: Theme.textSecondary
            horizontalAlignment: Text.AlignHCenter
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 52
            Layout.alignment: Qt.AlignHCenter
            spacing: 16

            Item {
                Layout.preferredWidth: 52
                Layout.preferredHeight: 52
                ModernButton {
                    anchors.centerIn: parent
                    width: 52
                    height: 52
                    text: "|◀"
                    tone: "secondary"
                    btnHeight: 52
                    fontSize: 15
                    onClicked: MusicService.previous()
                }
            }

            Item {
                Layout.preferredWidth: 56
                Layout.preferredHeight: 56
                Rectangle {
                    anchors.fill: parent
                    anchors.topMargin: 3
                    radius: 28
                    color: "#22000000"
                }
                Rectangle {
                    anchors.fill: parent
                    radius: 28
                    color: MusicService.userWantsPlay ? "#0066D6" : Theme.accent
                    border.color: "#FFFFFF33"
                    Text {
                        anchors.centerIn: parent
                        text: MusicService.userWantsPlay ? "||" : "▶"
                        font.pixelSize: 20
                        font.bold: true
                        color: "white"
                    }
                    MouseArea {
                        anchors.fill: parent
                        enabled: MusicService.ready
                        onClicked: MusicService.toggle()
                    }
                }
            }

            Item {
                Layout.preferredWidth: 52
                Layout.preferredHeight: 52
                ModernButton {
                    anchors.centerIn: parent
                    width: 52
                    height: 52
                    text: "▶|"
                    tone: "secondary"
                    btnHeight: 52
                    fontSize: 15
                    onClicked: MusicService.next()
                }
            }
        }
    }
}
