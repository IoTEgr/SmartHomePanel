pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: root

    Rectangle {
        id: syncDot
        anchors { right: parent.right; top: parent.top; margins: 10 }
        width: 8; height: 8; radius: 4
        color: NtpService.synced ? "#34C759" : "#FF9500"
        MouseArea { anchors.fill: parent; onClicked: NtpService.syncNow() }
        SequentialAnimation on opacity {
            running: !NtpService.synced
            loops: Animation.Infinite
            NumberAnimation { to: 0.3; duration: 800 }
            NumberAnimation { to: 1.0; duration: 800 }
        }
    }

    Text {
        anchors { right: syncDot.left; rightMargin: 4; verticalCenter: syncDot.verticalCenter }
        text: NtpService.synced ? "NTP" : "同步中"
        font { pixelSize: 10; family: Theme.fontFamily }
        color: "#7A8499"
    }

    Column {
        anchors.centerIn: parent
        spacing: 8

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: NtpService.currentTime
            font { pixelSize: 68; bold: true; family: Theme.fontFamily; letterSpacing: 2 }
            color: "#1A1D23"
            renderType: Text.NativeRendering
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: NtpService.currentDate + "  " + NtpService.weekday
            font { pixelSize: 16; family: Theme.fontFamily }
            color: "#7A8499"
        }
    }
}
