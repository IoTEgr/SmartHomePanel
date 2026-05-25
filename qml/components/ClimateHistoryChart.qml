pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Canvas {
    id: chart
    property var tempSeries: []
    property var humiditySeries: []

    onTempSeriesChanged: requestPaint()
    onHumiditySeriesChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    onPaint: {
        const ctx = getContext("2d")
        ctx.reset()
        const w = width, h = height
        if (w < 40 || h < 30)
            return

        const padL = 34, padR = 6, padT = 14, padB = 22
        const plotW = w - padL - padR
        const plotH = h - padT - padB

        function toNumbers(raw) {
            if (!raw || raw.length === 0)
                return []
            const out = []
            for (let i = 0; i < raw.length; ++i)
                out.push(Number(raw[i]))
            return out
        }

        function range(series, fallbackMin, fallbackMax) {
            if (series.length === 0)
                return { min: fallbackMin, max: fallbackMax }
            let min = series[0], max = series[0]
            for (let i = 1; i < series.length; ++i) {
                min = Math.min(min, series[i])
                max = Math.max(max, series[i])
            }
            if (max - min < 0.5) {
                min -= 1
                max += 1
            } else {
                const pad = (max - min) * 0.08
                min -= pad
                max += pad
            }
            return { min, max }
        }

        function drawLine(series, color, yMin, yMax) {
            if (!series || series.length === 0)
                return
            const n = series.length
            const span = Math.max(1, n - 1)
            ctx.strokeStyle = color
            ctx.lineWidth = 2.5
            ctx.lineJoin = "round"
            ctx.lineCap = "round"
            ctx.beginPath()
            for (let i = 0; i < n; ++i) {
                const x = padL + (i / span) * plotW
                const v = series[i]
                const y = padT + plotH - ((v - yMin) / (yMax - yMin)) * plotH
                if (i === 0)
                    ctx.moveTo(x, y)
                else
                    ctx.lineTo(x, y)
            }
            ctx.stroke()
        }

        const temps = toNumbers(tempSeries)
        const hums = toNumbers(humiditySeries)
        const tR = range(temps, 15, 35)
        const hR = range(hums, 30, 90)

        ctx.strokeStyle = "#E8ECF2"
        ctx.lineWidth = 1
        ctx.fillStyle = "#9AA3B5"
        ctx.font = "9px sans-serif"

        for (let g = 0; g <= 4; ++g) {
            const y = padT + (plotH * g) / 4
            ctx.beginPath()
            ctx.moveTo(padL, y)
            ctx.lineTo(w - padR, y)
            ctx.stroke()
            const tVal = tR.max - (tR.max - tR.min) * g / 4
            ctx.fillStyle = "#FF6B4A"
            ctx.fillText(tVal.toFixed(0) + "°", 2, y + 3)
            const hVal = hR.max - (hR.max - hR.min) * g / 4
            ctx.fillStyle = "#4A9EFF"
            ctx.fillText(hVal.toFixed(0) + "%", 18, y + 3)
        }

        ctx.strokeStyle = "#C8D0DC"
        ctx.beginPath()
        ctx.moveTo(padL, padT)
        ctx.lineTo(padL, h - padB)
        ctx.lineTo(w - padR, h - padB)
        ctx.stroke()

        const labels = ["-24h", "-18h", "-12h", "-6h", "现在"]
        for (let i = 0; i < labels.length; ++i) {
            const x = padL + (plotW * i) / (labels.length - 1)
            ctx.fillStyle = "#9AA3B5"
            ctx.fillText(labels[i], x - 12, h - 6)
        }

        drawLine(temps, "#FF6B4A", tR.min, tR.max)
        drawLine(hums, "#4A9EFF", hR.min, hR.max)

        ctx.font = "10px sans-serif"
        ctx.fillStyle = "#FF6B4A"
        ctx.fillText("温度", padL, 10)
        ctx.fillStyle = "#4A9EFF"
        ctx.fillText("湿度", padL + 36, 10)
    }
}
