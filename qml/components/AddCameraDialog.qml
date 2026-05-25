pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import SmartHomePanel

Popup {
    id: dlg
    anchors.centerIn: Overlay.overlay
    width: 400
    height: 280
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    background: Rectangle {
        radius: 20
        color: Theme.card
        border.color: "#14000000"
    }

    Column {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 12

        Text { text: "添加摄像头"; font.pixelSize: 18; font.bold: true }

        TextField { id: nameField; width: parent.width; placeholderText: "名称" }
        TextField {
            id: ipField
            width: parent.width
            placeholderText: "IP（默认 192.168.31.189）"
            text: "192.168.31.189"
        }
        TextField {
            id: pathField
            width: parent.width
            placeholderText: "RTSP 路径"
            text: ":8554/live"
        }

        Row {
            spacing: 12
            anchors.horizontalCenter: parent.horizontalCenter
            ModernButton {
                text: "取消"
                tone: "secondary"
                onClicked: dlg.close()
            }
            ModernButton {
                text: "添加"
                tone: "primary"
                onClicked: {
                    if (ipField.text.length > 0 && nameField.text.length > 0) {
                        CameraService.addCamera(nameField.text, ipField.text, pathField.text)
                        dlg.close()
                        nameField.text = ""
                        ipField.text = ""
                    }
                }
            }
        }
    }
}
