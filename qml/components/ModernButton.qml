pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

/** 圆角立体按钮：primary | secondary | danger */
Item {
    id: root
    property string text: ""
    property string tone: "secondary"
    property bool pressed: false
    property bool enabled: true
    property int btnHeight: 36
    property int fontSize: 13

    signal clicked()

    implicitWidth: label.implicitWidth + 28
    implicitHeight: btnHeight

    readonly property color fillColor: {
        if (!enabled) return "#E8ECF0"
        if (tone === "primary") return pressed ? "#0066D6" : "#007AFF"
        if (tone === "danger") return pressed ? "#D92D20" : "#F04438"
        return pressed ? "#D8DEE8" : "#F0F3F8"
    }
    readonly property color textColor: {
        if (!enabled) return "#A0A8B8"
        if (tone === "primary" || tone === "danger") return "#FFFFFF"
        return Theme.textPrimary
    }

    Rectangle {
        anchors.fill: parent
        anchors.topMargin: 2
        radius: 12
        color: "#18000000"
        visible: enabled
    }

    Rectangle {
        id: face
        anchors.fill: parent
        radius: 12
        color: root.fillColor
        border.color: tone === "secondary" ? "#D0D8E4" : "transparent"
        border.width: 1

        Text {
            id: label
            anchors.centerIn: parent
            text: root.text
            font.pixelSize: root.fontSize
            font.bold: tone === "primary"
            color: root.textColor
        }
    }

    MouseArea {
        anchors.fill: parent
        enabled: root.enabled
        onPressed: root.pressed = true
        onReleased: root.pressed = false
        onCanceled: root.pressed = false
        onClicked: root.clicked()
    }
}
