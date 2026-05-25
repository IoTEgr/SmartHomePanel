pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

CardContainer {
    id: root
    implicitWidth: 200
    implicitHeight: 200

    Item {
        anchors.fill: parent
        anchors.margins: 12

        Canvas {
            id: gauge
            anchors.centerIn: parent
            width: 140
            height: 140
            onPaint: {
                const ctx = getContext("2d")
                ctx.reset()
                const cx = width / 2, cy = height / 2, r = 58
                const load = CpuService.loadPercent / 100

                ctx.lineWidth = 12
                ctx.strokeStyle = "#E8ECF2"
                ctx.beginPath()
                ctx.arc(cx, cy, r, Math.PI * 0.75, Math.PI * 2.25, false)
                ctx.stroke()

                const grad = ctx.createLinearGradient(0, 0, width, height)
                grad.addColorStop(0, "#34C759")
                grad.addColorStop(0.6, "#FFCC00")
                grad.addColorStop(1, "#FF3B30")
                ctx.strokeStyle = grad
                ctx.beginPath()
                ctx.arc(cx, cy, r, Math.PI * 0.75,
                        Math.PI * 0.75 + Math.PI * 1.5 * load, false)
                ctx.stroke()
            }
            Connections {
                target: CpuService
                function onLoadChanged() { gauge.requestPaint() }
            }
            Component.onCompleted: requestPaint()
        }

        Text {
            anchors.centerIn: gauge
            anchors.verticalCenterOffset: 4
            text: CpuService.loadText
            font.pixelSize: 26
            font.bold: true
            color: Theme.textPrimary
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 8
            text: "CPU 负载"
            font.pixelSize: 12
            color: Theme.textSecondary
        }
    }
}
