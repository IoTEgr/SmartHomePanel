pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import SmartHomePanel

Item {
    anchors.fill: parent

    ScrollView {
        id: scrollView
        anchors.fill: parent
        anchors.margins: Theme.gutter
        clip: true
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

        GridLayout {
            id: grid
            width: Math.max(200, scrollView.width - Theme.gutter)
            columns: 4
            columnSpacing: Theme.gutter
            rowSpacing: Theme.gutter

            Repeater {
                model: DeviceService
                delegate: DeviceCard {
                    required property int index
                    Layout.preferredWidth: Theme.deviceCardW
                    Layout.preferredHeight: 96
                    device: DeviceService.deviceAt(index)
                }
            }
        }
    }
}
