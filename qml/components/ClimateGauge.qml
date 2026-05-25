pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

/** 温湿度：左侧图标 + 右侧大号数值 */
Item {
    id: root
    property string gaugeType: "temp"
    property real value: 0
    property real displayValue: 0
    property string unit: "°C"
    property string labelPrefix: ""
    property color fillColor: gaugeType === "temp" ? "#34C759" : "#4A9EFF"

    readonly property int iconSide: 56

    implicitWidth: iconSide + 8 + valueText.implicitWidth
    implicitHeight: Math.max(iconSide, valueText.implicitHeight)

    RowLayout {
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        spacing: 6

        UiIcon {
            Layout.preferredWidth: iconSide
            Layout.preferredHeight: iconSide
            Layout.alignment: Qt.AlignVCenter
            icon: root.gaugeType === "temp" ? "temp" : "humidity"
            iconSize: iconSide
            tint: root.gaugeType === "temp" ? root.fillColor : "#4A9EFF"
        }

        Text {
            id: valueText
            Layout.alignment: Qt.AlignVCenter
            text: root.displayValue.toFixed(1) + root.unit
            font.pixelSize: 24
            font.bold: true
            color: root.gaugeType === "temp" ? root.fillColor : Theme.textPrimary
        }
    }
}
