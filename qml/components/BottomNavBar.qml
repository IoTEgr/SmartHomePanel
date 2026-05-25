pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Item {
    id: root
    property int currentIndex: 0
    signal tabSelected(int index)

    readonly property var tabs: [
        { icon: "home", label: "首页" },
        { icon: "monitor", label: "监控" },
        { icon: "device", label: "设备" },
        { icon: "scene", label: "场景" },
        { icon: "settings", label: "设置" }
    ]

    implicitWidth: Theme.navBarWidth
    implicitHeight: Theme.navHeight

    Rectangle {
        anchors.fill: bg
        anchors.topMargin: 3
        radius: bg.radius
        color: "#14000000"
    }

    Rectangle {
        id: bg
        anchors.fill: parent
        radius: height / 2
        color: Theme.navGlass
        border.color: "#12000000"
        border.width: 1
        clip: true

        Row {
            anchors.fill: parent
            spacing: 0

            Repeater {
                model: root.tabs.length
                delegate: Item {
                    required property int index
                    width: bg.width / root.tabs.length
                    height: bg.height

                    Rectangle {
                        anchors.centerIn: parent
                        width: parent.width - 6
                        height: parent.height - 8
                        radius: height / 2
                        color: root.currentIndex === index ? Theme.accentSoft : "transparent"
                    }

                    Column {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 9
                        spacing: 3

                        UiIcon {
                            anchors.horizontalCenter: parent.horizontalCenter
                            icon: root.tabs[index].icon
                            iconSize: 22
                            tint: root.currentIndex === index ? Theme.accent : Theme.textSecondary
                        }
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: root.tabs[index].label
                            font.pixelSize: 10
                            font.family: Theme.fontFamily
                            color: root.currentIndex === index ? Theme.accent : Theme.textSecondary
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        z: 10
                        onClicked: {
                            if (root.currentIndex === index)
                                return
                            root.currentIndex = index
                            root.tabSelected(index)
                        }
                    }
                }
            }
        }
    }
}
