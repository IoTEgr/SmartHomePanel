pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: root
    width: visible ? contentRow.width + 28 : 0
    height: visible ? 50 : 0
    visible: AiService.visible
    opacity: visible ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: 200 } }

    Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: "#1C1C1E"
        border.color: "#33FFFFFF"
        border.width: 1
    }

    Row {
        id: contentRow
        anchors.centerIn: parent
        spacing: 10

        UiIcon { icon: "scene"; iconSize: 20; tint: "#FFD60A"; anchors.verticalCenter: parent.verticalCenter }

        Column {
            width: 168
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2
            Text {
                text: AiService.title
                color: "white"
                font.pixelSize: 15
                font.bold: true
                width: parent.width
                elide: Text.ElideRight
            }
            Text {
                text: AiService.message
                color: "#BBBBBB"
                font.pixelSize: 13
                elide: Text.ElideRight
                width: parent.width
            }
        }

        Row {
            spacing: 8
            anchors.verticalCenter: parent.verticalCenter

            Rectangle {
                width: 32; height: 32; radius: 16
                color: "#34C759"
                Text { anchors.centerIn: parent; text: "✓"; color: "white"; font.pixelSize: 14 }
                MouseArea { anchors.fill: parent; onClicked: AiService.accept() }
            }
            Rectangle {
                width: 32; height: 32; radius: 16
                color: "#FF3B30"
                Text { anchors.centerIn: parent; text: "✕"; color: "white"; font.pixelSize: 14 }
                MouseArea { anchors.fill: parent; onClicked: AiService.dismiss() }
            }
        }
    }
}
