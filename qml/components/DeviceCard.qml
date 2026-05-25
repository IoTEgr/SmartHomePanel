pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

CardContainer {
    id: card
    property var device: null
    implicitWidth: Theme.deviceCardW
    implicitHeight: 96

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 14
        anchors.topMargin: 10
        anchors.bottomMargin: 10
        spacing: 8

        UiIcon {
            Layout.alignment: Qt.AlignVCenter
            icon: {
                if (!card.device) return "device"
                if (card.device.type === "relay") return "socket"
                if (card.device.type === "light") return "lamp"
                if (card.device.type === "light_sensor") return "sun"
                if (card.device.type === "window") return "window"
                if (card.device.type === "mqtt") return "fan"
                return "device"
            }
            iconSize: 28
            tint: Theme.accent
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.maximumWidth: parent.width - 90
            spacing: 2
            Text {
                Layout.fillWidth: true
                text: card.device ? card.device.name : ""
                font.pixelSize: 14
                font.bold: true
                color: Theme.textPrimary
                elide: Text.ElideRight
            }
            Text {
                Layout.fillWidth: true
                text: card.device ? card.device.statusText : ""
                font.pixelSize: 10
                color: Theme.textSecondary
                elide: Text.ElideRight
            }
        }

        RoundSwitch {
            Layout.alignment: Qt.AlignVCenter
            Layout.rightMargin: 4
            visible: card.device && card.device.type !== "light_sensor"
            checked: card.device ? card.device.on : false
            switchWidth: 50
            switchHeight: 28
            onToggled: function (on) {
                if (card.device)
                    card.device.on = on
            }
        }
    }
}
