pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

CardContainer {
    id: card
    property string sceneName: ""
    property string sceneId: ""
    property string sceneDesc: ""
    property int sceneIndex: 0
    property bool sceneOn: false

    readonly property string sceneIcon: {
        if (sceneId === "home") return "home"
        if (sceneId === "sleep") return "moon"
        if (sceneId === "away") return "door"
        const icons = ["lamp", "socket", "window", "fan", "sun", "settings"]
        return icons[sceneIndex % icons.length]
    }

    signal activated()
    signal toggled(bool on)

    implicitWidth: Theme.sceneCardW
    implicitHeight: 96

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 10
        anchors.rightMargin: 12
        anchors.topMargin: 8
        anchors.bottomMargin: 8
        spacing: 8

        UiIcon {
            Layout.alignment: Qt.AlignVCenter
            icon: card.sceneIcon
            iconSize: 28
            tint: card.sceneOn ? Theme.accent : Theme.textSecondary
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2
            Text {
                Layout.fillWidth: true
                text: card.sceneName
                font.pixelSize: 13
                font.bold: true
                color: Theme.textPrimary
                elide: Text.ElideRight
            }
            Text {
                Layout.fillWidth: true
                text: card.sceneDesc
                font.pixelSize: 10
                color: Theme.textSecondary
                elide: Text.ElideRight
                maximumLineCount: 2
                wrapMode: Text.Wrap
            }
        }

        RoundSwitch {
            Layout.alignment: Qt.AlignVCenter
            Layout.rightMargin: 2
            checked: card.sceneOn
            switchWidth: 48
            switchHeight: 26
            onToggled: function (on) {
                card.sceneOn = on
                if (on)
                    card.activated()
                card.toggled(on)
            }
        }
    }
}
