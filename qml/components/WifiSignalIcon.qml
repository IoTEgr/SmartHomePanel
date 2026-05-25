pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: root
    property int strength: 0
    property color barColor: Theme.accent
    width: 22
    height: 16

    readonly property int bars: strength >= 75 ? 4 : strength >= 55 ? 3 : strength >= 35 ? 2 : strength >= 15 ? 1 : 0

    Row {
        id: barRow
        anchors.bottom: parent.bottom
        spacing: 2
        Repeater {
            model: 4
            delegate: Rectangle {
                required property int index
                width: 3
                height: 4 + index * 3
                radius: 1
                color: index < root.bars ? root.barColor : "#D0D5DD"
                anchors.bottom: barRow.bottom
            }
        }
    }
}
