pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: root
    property bool checked: false
    property int switchWidth: 88
    property int switchHeight: 44

    width: switchWidth
    height: switchHeight
    signal toggled(bool checked)

    Rectangle {
        id: track
        anchors.fill: parent
        radius: height / 2
        color: root.checked ? Theme.accent : "#D8DEE8"
        Behavior on color { ColorAnimation { duration: 150 } }

        Rectangle {
            width: root.switchHeight - 8
            height: width
            radius: width / 2
            color: "white"
            anchors.verticalCenter: parent.verticalCenter
            x: root.checked ? parent.width - width - 4 : 4
            Behavior on x { NumberAnimation { duration: 150; easing.type: Easing.OutCubic } }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            root.checked = !root.checked
            root.toggled(root.checked)
        }
    }
}
