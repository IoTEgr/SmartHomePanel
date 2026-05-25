pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: hud
    z: 300
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.rightMargin: 4
    anchors.bottomMargin: 4
    width: fpsLabel.implicitWidth
    height: fpsLabel.implicitHeight

    property int frameCount: 0
    property int displayedFps: 0

    FrameAnimation {
        running: true
        onTriggered: frameCount++
    }

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            displayedFps = frameCount
            frameCount = 0
        }
    }

    Text {
        id: fpsLabel
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        text: displayedFps.toString()
        color: "#1A1D23"
        font.pixelSize: 15
        font.bold: true
        font.family: Theme.fontFamilyMono
        style: Text.Outline
        styleColor: "#CCFFFFFF"
    }
}
