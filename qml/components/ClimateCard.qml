pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

CardContainer {
    id: root

    readonly property color tempColor: {
        const t = ClimateService.temperature
        if (t < 28)
            return "#34C759"
        if (t <= 35)
            return "#FF9500"
        return "#FF3B30"
    }

    Text {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 12
        text: "室内环境"
        font.pixelSize: 16
        font.bold: true
        color: Theme.textPrimary
        z: 2
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        anchors.topMargin: 36
        spacing: 10

        ColumnLayout {
            Layout.preferredWidth: 130
            Layout.alignment: Qt.AlignLeft | Qt.AlignVCenter
            spacing: 26

            ClimateGauge {
                gaugeType: "temp"
                fillColor: root.tempColor
                value: Math.max(0, Math.min(100, (ClimateService.temperature - 10) / 30 * 100))
                displayValue: ClimateService.temperature
                unit: "°C"
            }
            ClimateGauge {
                gaugeType: "humidity"
                value: Math.max(0, Math.min(100, ClimateService.humidity))
                displayValue: ClimateService.humidity
                unit: "%"
            }
        }

        ClimateHistoryChart {
            Layout.fillWidth: true
            Layout.fillHeight: true
            tempSeries: ClimateService.tempHistory
            humiditySeries: ClimateService.humidityHistory
        }
    }
}
