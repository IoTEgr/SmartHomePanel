pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import SmartHomePanel

Item {
    anchors.fill: parent

    GridLayout {
        anchors.centerIn: parent
        width: Theme.homeGridW
        height: Theme.homeGridH
        columns: 2
        rows: 2
        columnSpacing: Theme.gutter
        rowSpacing: Theme.gutter

        WeatherCard {
            Layout.row: 0
            Layout.column: 0
            Layout.preferredWidth: Theme.homeCellW
            Layout.preferredHeight: Theme.homeCellH
            Layout.maximumWidth: Theme.homeCellW
            Layout.maximumHeight: Theme.homeCellH
        }

        CardContainer {
            Layout.row: 0
            Layout.column: 1
            Layout.preferredWidth: Theme.homeCellW
            Layout.preferredHeight: Theme.homeCellH
            ClockPanel { anchors.fill: parent }
        }

        ClimateCard {
            Layout.row: 1
            Layout.column: 0
            Layout.preferredWidth: Theme.homeCellW
            Layout.preferredHeight: Theme.homeCellH
        }

        MusicPlayerCard {
            Layout.row: 1
            Layout.column: 1
            Layout.preferredWidth: Theme.homeCellW
            Layout.preferredHeight: Theme.homeCellH
        }
    }
}
