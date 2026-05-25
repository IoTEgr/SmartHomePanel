pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

CardContainer {
    id: root

    readonly property int iconBox: 100
    readonly property int topH: 108
    readonly property int forecastH: Math.max(120, height - topH - 24)

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        anchors.bottomMargin: 14
        spacing: 6

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: topH

            Image {
                id: wxIcon
                width: iconBox
                height: iconBox
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                source: WeatherService.iconUrl
                fillMode: Image.PreserveAspectFit
                smooth: true
            }

            Column {
                anchors.left: wxIcon.right
                anchors.leftMargin: 8
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                spacing: 3

                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignRight
                    text: WeatherService.ready ? (WeatherService.temperature + "°") : "--°"
                    font.pixelSize: 42
                    font.bold: true
                    color: Theme.textPrimary
                }
                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignRight
                    text: WeatherService.condition
                    font.pixelSize: 17
                    color: Theme.textPrimary
                    elide: Text.ElideLeft
                }
                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignRight
                    text: WeatherService.ready
                          ? (WeatherService.tempLow + "° ~ " + WeatherService.tempHigh + "°")
                          : "-- ~ --"
                    font.pixelSize: 15
                    color: Theme.textSecondary
                }
                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignRight
                    visible: !WeatherService.ready && WeatherService.lastError.length > 0
                    text: WeatherService.lastError
                    font.pixelSize: 11
                    color: "#CC3300"
                    wrapMode: Text.WordWrap
                }
                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignRight
                    text: WeatherService.ready ? WeatherService.city : "深圳"
                    font.pixelSize: 15
                    font.bold: true
                    color: Theme.textSecondary
                    elide: Text.ElideLeft
                }
            }
        }

        Item { Layout.fillHeight: true; Layout.minimumHeight: 4 }

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: forecastH
            Layout.bottomMargin: 6
            spacing: 4

            Repeater {
                model: WeatherService.forecast
                delegate: Item {
                    required property string week
                    required property string dateLabel
                    required property string condition
                    required property string iconUrl
                    required property string tempLow
                    required property string tempHigh

                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Column {
                        anchors.bottom: parent.bottom
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: parent.width
                        spacing: 3

                        Image {
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: Math.min(44, parent.width - 4)
                            height: width
                            source: iconUrl
                            fillMode: Image.PreserveAspectFit
                        }
                        Text {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            text: week
                            font.pixelSize: 12
                            font.bold: true
                            color: Theme.textPrimary
                        }
                        Text {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            text: dateLabel
                            font.pixelSize: 10
                            color: Theme.textSecondary
                        }
                        Text {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            text: condition
                            font.pixelSize: 10
                            color: Theme.textSecondary
                            elide: Text.ElideRight
                            maximumLineCount: 1
                        }
                        Text {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            text: tempLow + "~" + tempHigh + "°"
                            font.pixelSize: 10
                            color: Theme.textSecondary
                        }
                    }
                }
            }
        }
    }
}
