pragma ComponentBehavior: Bound

import QtQuick

Rectangle {
    id: root

    property int cardRadius: 16
    property color cardColor: "#FFFFFF"
    property bool flat: false
    property int shadowSpread: 8
    property int shadowOffsetX: 0
    property int shadowOffsetY: 3
    property color shadowColor: "#1A000000"
    default property alias contentItem: innerContainer.data

    radius: cardRadius
    color: "transparent"

    Rectangle {
        id: shadowOuter
        visible: !root.flat
        z: -2
        anchors.fill: parent
        anchors.leftMargin: -root.shadowSpread + root.shadowOffsetX
        anchors.rightMargin: -root.shadowSpread - root.shadowOffsetX
        anchors.topMargin: -root.shadowSpread + root.shadowOffsetY
        anchors.bottomMargin: -root.shadowSpread - root.shadowOffsetY
        radius: root.cardRadius + 4
        color: root.shadowColor
        opacity: 0.14
    }

    Rectangle {
        id: shadowMid
        visible: !root.flat
        z: -1
        anchors.fill: parent
        anchors.leftMargin: -root.shadowSpread * 0.6 + root.shadowOffsetX
        anchors.rightMargin: -root.shadowSpread * 0.6 - root.shadowOffsetX
        anchors.topMargin: -root.shadowSpread * 0.6 + root.shadowOffsetY
        anchors.bottomMargin: -root.shadowSpread * 0.6 - root.shadowOffsetY
        radius: root.cardRadius + 2
        color: root.shadowColor
        opacity: 0.22
    }

    Rectangle {
        id: innerContainer
        anchors.fill: parent
        radius: root.cardRadius
        color: root.cardColor
        clip: true
        z: 0
    }
}
