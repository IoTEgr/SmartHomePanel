pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import SmartHomePanel

Item {
    id: root
    anchors.fill: parent

    property bool pageActive: false
    property var keyboardHost: null
    property var presentKeyboard: null

    function openKeyboard(field) {
        if (presentKeyboard) {
            presentKeyboard(field)
            return
        }
        if (!keyboardHost)
            return
        keyboardHost.targetField = field
        keyboardHost.keyboardVisible = true
    }

    onPageActiveChanged: {
        if (pageActive) {
            WifiService.scan()
            WifiService.setAutoRefresh(true)
        } else {
            WifiService.setAutoRefresh(false)
            if (keyboardHost)
                keyboardHost.keyboardVisible = false
        }
    }

    WifiConnectDialog {
        id: wifiDlg
        onOpened: pwdField.text = ""
        onClosed: pwdField.text = ""

        contentItem: ColumnLayout {
            spacing: 12
            Text {
                Layout.fillWidth: true
                text: wifiDlg.targetSsid
                font.pixelSize: 16
                font.bold: true
                color: Theme.textPrimary
                elide: Text.ElideRight
            }
            TextField {
                id: pwdField
                Layout.fillWidth: true
                placeholderText: "WiFi 密码"
                echoMode: TextInput.Password
                TapHandler {
                    onTapped: {
                        pwdField.forceActiveFocus()
                        root.openKeyboard(pwdField)
                    }
                }
            }
        }

        footer: Item {
            implicitHeight: 48
            Row {
                anchors.centerIn: parent
                spacing: 8
            ModernButton {
                text: "取消"
                tone: "secondary"
                onClicked: wifiDlg.close()
            }
            ModernButton {
                text: "连接"
                tone: "primary"
                onClicked: {
                    WifiService.connectNetwork(wifiDlg.targetSsid, pwdField.text)
                    wifiDlg.close()
                }
            }
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.gutter
        spacing: Theme.gutter

        Text {
            text: "设置"
            font.pixelSize: 22
            font.bold: true
            color: Theme.textPrimary
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: Theme.settingsTopH
            spacing: Theme.gutter

            CardContainer {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 6

                    RowLayout {
                        Text {
                            text: "网络"
                            font.pixelSize: 15
                            font.bold: true
                            Layout.fillWidth: true
                        }
                        ModernButton {
                            text: WifiService.scanning ? "扫描中…" : "刷新"
                            tone: "primary"
                            enabled: !WifiService.scanning
                            implicitWidth: 72
                            onClicked: WifiService.scan()
                        }
                    }

                    Text {
                        Layout.fillWidth: true
                        visible: WifiService.lastError.length > 0 && WifiService.count === 0
                        text: WifiService.lastError
                        font.pixelSize: 10
                        color: "#CC3300"
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        Layout.fillWidth: true
                        visible: WifiService.connectedSsid.length > 0
                        text: "已连接: " + WifiService.connectedSsid
                        font.pixelSize: 11
                        font.bold: true
                        color: Theme.accent
                    }

                    Text {
                        Layout.fillWidth: true
                        visible: WifiService.count > 0
                        text: "附近 " + WifiService.count + " 个网络"
                        font.pixelSize: 10
                        color: Theme.textSecondary
                    }

                    ListView {
                        id: wifiList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: WifiService
                        spacing: 3
                        delegate: Rectangle {
                            required property string ssid
                            required property int signal
                            required property bool connected
                            width: wifiList.width
                            height: 36
                            radius: 8
                            color: connected ? Theme.accentSoft : "#F5F7FA"
                            border.color: connected ? Theme.accent : "transparent"
                            border.width: connected ? 1 : 0

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 8
                                WifiSignalIcon {
                                    strength: signal
                                    barColor: connected ? Theme.accent : Theme.textSecondary
                                }
                                Text {
                                    Layout.fillWidth: true
                                    text: ssid
                                    font.pixelSize: 13
                                    font.bold: connected
                                    elide: Text.ElideRight
                                }
                                Text {
                                    text: connected ? "已连接" : (signal + "%")
                                    font.pixelSize: 10
                                    color: connected ? Theme.accent : Theme.textSecondary
                                }
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    if (connected)
                                        return
                                    wifiDlg.targetSsid = ssid
                                    wifiDlg.open()
                                }
                            }
                        }
                    }
                }
            }

            CardContainer {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 6

                    Text { text: "固件 OTA"; font.pixelSize: 15; font.bold: true }
                    Text {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        text: "当前 " + OtaService.currentVersion
                              + (OtaService.updateAvailable ? " → " + OtaService.latestVersion : " (最新)")
                        font.pixelSize: 12
                    }
                    Text {
                        Layout.fillWidth: true
                        text: OtaService.status
                        font.pixelSize: 11
                        color: Theme.textSecondary
                        elide: Text.ElideRight
                    }
                    ProgressBar {
                        Layout.fillWidth: true
                        visible: OtaService.progress > 0 && OtaService.progress < 100
                        value: OtaService.progress / 100
                    }
                    Row {
                        spacing: 8
                        ModernButton {
                            text: "检查更新"
                            tone: "secondary"
                            onClicked: OtaService.checkForUpdates()
                        }
                        ModernButton {
                            text: "安装"
                            tone: "primary"
                            enabled: OtaService.updateAvailable
                            onClicked: OtaService.downloadAndInstall()
                        }
                    }
                }
            }
        }

        CardContainer {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: Theme.settingsLogMinH

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 6

                RowLayout {
                    Text {
                        text: "运行日志"
                        font.pixelSize: 15
                        font.bold: true
                        Layout.fillWidth: true
                    }
                    ModernButton {
                        text: "刷新"
                        tone: "secondary"
                        implicitWidth: 64
                        onClicked: LogService.reload()
                    }
                }

                ListView {
                    id: logList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: LogService
                    spacing: 4
                    delegate: Item {
                        required property string time
                        required property string level
                        required property string message
                        width: logList.width
                        height: msgText.height + 4

                        Row {
                            anchors.top: parent.top
                            anchors.left: parent.left
                            width: parent.width
                            spacing: 6
                            Text {
                                width: 118
                                text: time
                                font.pixelSize: 10
                                color: Theme.textSecondary
                            }
                            Text {
                                width: 40
                                text: level
                                font.pixelSize: 10
                                font.bold: level === "ERROR" || level === "WARN"
                                color: level === "ERROR" ? "#CC3300"
                                      : (level === "WARN" ? "#B8860B" : Theme.textPrimary)
                            }
                            Text {
                                id: msgText
                                width: parent.width - 118 - 40 - 12
                                text: message
                                font.pixelSize: 11
                                wrapMode: Text.Wrap
                                color: Theme.textPrimary
                            }
                        }
                    }
                }
            }
        }
    }
}
