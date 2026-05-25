pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

/** 自绘矢量图标，不依赖系统 emoji 字体 */
Item {
    id: root
    property string icon: "home"
    property color tint: Theme.textPrimary
    property int iconSize: 24

    width: iconSize
    height: iconSize

    onIconChanged: canvas.requestPaint()
    onTintChanged: canvas.requestPaint()
    onIconSizeChanged: {
        width = iconSize
        height = iconSize
        canvas.requestPaint()
    }

    Canvas {
        id: canvas
        width: root.iconSize
        height: root.iconSize
        onPaint: {
            const ctx = getContext("2d")
            ctx.reset()
            const s = width
            const lw = Math.max(1.6, s / 13)
            ctx.strokeStyle = root.tint
            ctx.fillStyle = root.tint
            ctx.lineWidth = lw
            ctx.lineCap = "round"
            ctx.lineJoin = "round"

            switch (root.icon) {
            case "home":
                // 屋顶三角形
                ctx.beginPath()
                ctx.moveTo(s * 0.5, s * 0.14)
                ctx.lineTo(s * 0.86, s * 0.44)
                ctx.lineTo(s * 0.74, s * 0.44)
                ctx.lineTo(s * 0.74, s * 0.82)
                ctx.lineTo(s * 0.26, s * 0.82)
                ctx.lineTo(s * 0.26, s * 0.44)
                ctx.lineTo(s * 0.14, s * 0.44)
                ctx.closePath()
                ctx.stroke()
                // 门
                ctx.fillRect(s * 0.42, s * 0.56, s * 0.16, s * 0.26)
                break

            case "monitor":
                // 屏幕
                const mTop = s * 0.2
                const mBot = s * 0.6
                const mLeft = s * 0.12
                const mRight = s * 0.88
                ctx.strokeRect(mLeft, mTop, mRight - mLeft, mBot - mTop)
                // 支架
                ctx.beginPath()
                ctx.moveTo(s * 0.5, mBot)
                ctx.lineTo(s * 0.5, s * 0.72)
                ctx.stroke()
                // 底座
                ctx.beginPath()
                ctx.moveTo(s * 0.32, s * 0.72)
                ctx.lineTo(s * 0.68, s * 0.72)
                ctx.stroke()
                // 底座加宽
                ctx.beginPath()
                ctx.moveTo(s * 0.28, s * 0.78)
                ctx.lineTo(s * 0.72, s * 0.78)
                ctx.stroke()
                break

            case "device":
                // 手机外框，圆角矩形
                const dx = s * 0.28
                const dy = s * 0.12
                const dw = s * 0.44
                const dh = s * 0.76
                const dr = s * 0.06
                ctx.beginPath()
                ctx.moveTo(dx + dr, dy)
                ctx.lineTo(dx + dw - dr, dy)
                ctx.arcTo(dx + dw, dy, dx + dw, dy + dr, dr)
                ctx.lineTo(dx + dw, dy + dh - dr)
                ctx.arcTo(dx + dw, dy + dh, dx + dw - dr, dy + dh, dr)
                ctx.lineTo(dx + dr, dy + dh)
                ctx.arcTo(dx, dy + dh, dx, dy + dh - dr, dr)
                ctx.lineTo(dx, dy + dr)
                ctx.arcTo(dx, dy, dx + dr, dy, dr)
                ctx.closePath()
                ctx.stroke()
                // Home 按钮
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.8, s * 0.04, 0, Math.PI * 2)
                ctx.stroke()
                // 屏幕区域线
                ctx.beginPath()
                ctx.moveTo(dx + s * 0.04, dy + s * 0.12)
                ctx.lineTo(dx + dw - s * 0.04, dy + s * 0.12)
                ctx.stroke()
                break

            case "scene":
                // 2x2 网格方块表示场景
                const gap = s * 0.06
                const cellSize = (s * 0.6 - gap) / 2
                const startX = s * 0.2
                const startY = s * 0.2
                ctx.strokeRect(startX, startY, cellSize, cellSize)
                ctx.strokeRect(startX + cellSize + gap, startY, cellSize, cellSize)
                ctx.strokeRect(startX, startY + cellSize + gap, cellSize, cellSize)
                ctx.strokeRect(startX + cellSize + gap, startY + cellSize + gap, cellSize, cellSize)
                // 左上填充表示当前激活
                ctx.fillRect(startX + lw, startY + lw, cellSize - lw * 2, cellSize - lw * 2)
                break

            case "settings":
                // 齿轮：外圈带齿 + 内圆
                const teeth = 8
                const outerR = s * 0.36
                const innerR = s * 0.28
                const toothH = s * 0.07
                ctx.beginPath()
                for (let i = 0; i < teeth; i++) {
                    const a1 = (i / teeth) * Math.PI * 2 - Math.PI / 2
                    const a2 = ((i + 0.35) / teeth) * Math.PI * 2 - Math.PI / 2
                    const a3 = ((i + 0.65) / teeth) * Math.PI * 2 - Math.PI / 2
                    const a4 = ((i + 1) / teeth) * Math.PI * 2 - Math.PI / 2
                    if (i === 0) {
                        ctx.moveTo(s * 0.5 + Math.cos(a1) * innerR, s * 0.5 + Math.sin(a1) * innerR)
                    }
                    ctx.lineTo(s * 0.5 + Math.cos(a2) * innerR, s * 0.5 + Math.sin(a2) * innerR)
                    ctx.lineTo(s * 0.5 + Math.cos(a2) * (innerR + toothH), s * 0.5 + Math.sin(a2) * (innerR + toothH))
                    ctx.lineTo(s * 0.5 + Math.cos(a3) * (innerR + toothH), s * 0.5 + Math.sin(a3) * (innerR + toothH))
                    ctx.lineTo(s * 0.5 + Math.cos(a3) * innerR, s * 0.5 + Math.sin(a3) * innerR)
                    ctx.lineTo(s * 0.5 + Math.cos(a4) * innerR, s * 0.5 + Math.sin(a4) * innerR)
                }
                ctx.closePath()
                ctx.stroke()
                // 中心圆
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.5, s * 0.1, 0, Math.PI * 2)
                ctx.stroke()
                break

            case "music":
                // 两个音符，用横梁连接
                const noteX1 = s * 0.3
                const noteX2 = s * 0.6
                const noteTop = s * 0.2
                const noteBot1 = s * 0.62
                const noteBot2 = s * 0.68
                const noteR = s * 0.09
                // 音符头
                ctx.beginPath()
                ctx.ellipse(noteX1, s * 0.7, noteR * 1.2, noteR, -0.3, 0, Math.PI * 2)
                ctx.fill()
                ctx.beginPath()
                ctx.ellipse(noteX2, s * 0.76, noteR * 1.2, noteR, -0.3, 0, Math.PI * 2)
                ctx.fill()
                // 音符杆
                ctx.beginPath()
                ctx.moveTo(noteX1 + noteR * 1.1, s * 0.68)
                ctx.lineTo(noteX1 + noteR * 1.1, noteTop)
                ctx.stroke()
                ctx.beginPath()
                ctx.moveTo(noteX2 + noteR * 1.1, s * 0.74)
                ctx.lineTo(noteX2 + noteR * 1.1, noteTop + s * 0.1)
                ctx.stroke()
                // 横梁
                ctx.lineWidth = lw * 2.2
                ctx.beginPath()
                ctx.moveTo(noteX1 + noteR * 1.1, noteTop)
                ctx.lineTo(noteX2 + noteR * 1.1, noteTop + s * 0.1)
                ctx.stroke()
                ctx.lineWidth = lw
                break

            case "temp":
                // 温度计：上方细管 + 下方圆形球
                const tCx = s * 0.5
                const tTubeW = s * 0.1
                const tTubeTop = s * 0.14
                const tTubeBot = s * 0.56
                const tBulbR = s * 0.14
                const tBulbCy = s * 0.7
                // 外轮廓：管 + 球
                ctx.beginPath()
                ctx.moveTo(tCx - tTubeW, tTubeTop + tTubeW)
                ctx.arcTo(tCx - tTubeW, tTubeTop, tCx, tTubeTop, tTubeW)
                ctx.arcTo(tCx + tTubeW, tTubeTop, tCx + tTubeW, tTubeTop + tTubeW, tTubeW)
                ctx.lineTo(tCx + tTubeW, tTubeBot)
                ctx.arc(tCx, tBulbCy, tBulbR, -0.4, Math.PI + 0.4)
                ctx.lineTo(tCx - tTubeW, tTubeBot)
                ctx.closePath()
                ctx.stroke()
                // 水银柱
                ctx.beginPath()
                ctx.arc(tCx, tBulbCy, tBulbR * 0.55, 0, Math.PI * 2)
                ctx.fill()
                ctx.fillRect(tCx - s * 0.035, s * 0.36, s * 0.07, tTubeBot - s * 0.36 + s * 0.04)
                // 刻度线
                for (let i = 0; i < 4; i++) {
                    const ty = tTubeTop + s * 0.1 + i * s * 0.1
                    ctx.beginPath()
                    ctx.moveTo(tCx + tTubeW + s * 0.02, ty)
                    ctx.lineTo(tCx + tTubeW + s * 0.08, ty)
                    ctx.stroke()
                }
                break

            case "humidity":
                // 水滴形状
                ctx.beginPath()
                ctx.moveTo(s * 0.5, s * 0.14)
                ctx.bezierCurveTo(s * 0.52, s * 0.22, s * 0.78, s * 0.48, s * 0.78, s * 0.62)
                ctx.bezierCurveTo(s * 0.78, s * 0.78, s * 0.66, s * 0.88, s * 0.5, s * 0.88)
                ctx.bezierCurveTo(s * 0.34, s * 0.88, s * 0.22, s * 0.78, s * 0.22, s * 0.62)
                ctx.bezierCurveTo(s * 0.22, s * 0.48, s * 0.48, s * 0.22, s * 0.5, s * 0.14)
                ctx.closePath()
                ctx.stroke()
                // 内部波浪线表示水
                ctx.beginPath()
                ctx.moveTo(s * 0.3, s * 0.66)
                ctx.quadraticCurveTo(s * 0.4, s * 0.6, s * 0.5, s * 0.66)
                ctx.quadraticCurveTo(s * 0.6, s * 0.72, s * 0.7, s * 0.66)
                ctx.stroke()
                break

            case "lamp":
                // 灯泡形状：上方圆形 + 下方灯座
                const lCx = s * 0.5
                const lCy = s * 0.38
                const lR = s * 0.2
                // 灯泡上半圆
                ctx.beginPath()
                ctx.arc(lCx, lCy, lR, Math.PI * 1.15, Math.PI * -0.15)
                // 向下收窄到灯座
                ctx.lineTo(lCx + s * 0.1, s * 0.62)
                ctx.lineTo(lCx - s * 0.1, s * 0.62)
                ctx.closePath()
                ctx.stroke()
                // 灯座横线
                ctx.beginPath()
                ctx.moveTo(lCx - s * 0.1, s * 0.66)
                ctx.lineTo(lCx + s * 0.1, s * 0.66)
                ctx.stroke()
                ctx.beginPath()
                ctx.moveTo(lCx - s * 0.08, s * 0.7)
                ctx.lineTo(lCx + s * 0.08, s * 0.7)
                ctx.stroke()
                ctx.beginPath()
                ctx.moveTo(lCx - s * 0.05, s * 0.74)
                ctx.lineTo(lCx + s * 0.05, s * 0.74)
                ctx.stroke()
                // 灯丝
                ctx.beginPath()
                ctx.moveTo(lCx - s * 0.06, s * 0.5)
                ctx.lineTo(lCx, s * 0.42)
                ctx.lineTo(lCx + s * 0.06, s * 0.5)
                ctx.stroke()
                // 光线
                for (let i = -2; i <= 2; i++) {
                    const ra = (i * Math.PI / 8) - Math.PI / 2
                    ctx.beginPath()
                    ctx.moveTo(lCx + Math.cos(ra) * (lR + s * 0.04), lCy + Math.sin(ra) * (lR + s * 0.04))
                    ctx.lineTo(lCx + Math.cos(ra) * (lR + s * 0.1), lCy + Math.sin(ra) * (lR + s * 0.1))
                    ctx.stroke()
                }
                break

            case "socket":
                // 圆形插座
                const sockR = s * 0.32
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.5, sockR, 0, Math.PI * 2)
                ctx.stroke()
                // 两个插孔（竖线）
                ctx.lineWidth = lw * 1.5
                ctx.beginPath()
                ctx.moveTo(s * 0.38, s * 0.38)
                ctx.lineTo(s * 0.38, s * 0.5)
                ctx.stroke()
                ctx.beginPath()
                ctx.moveTo(s * 0.62, s * 0.38)
                ctx.lineTo(s * 0.62, s * 0.5)
                ctx.stroke()
                // 接地孔（底部短横线）
                ctx.beginPath()
                ctx.moveTo(s * 0.44, s * 0.62)
                ctx.lineTo(s * 0.56, s * 0.62)
                ctx.stroke()
                ctx.lineWidth = lw
                break

            case "window":
                // 窗户外框
                ctx.strokeRect(s * 0.16, s * 0.16, s * 0.68, s * 0.68)
                // 十字分隔
                ctx.beginPath()
                ctx.moveTo(s * 0.5, s * 0.16)
                ctx.lineTo(s * 0.5, s * 0.84)
                ctx.moveTo(s * 0.16, s * 0.5)
                ctx.lineTo(s * 0.84, s * 0.5)
                ctx.stroke()
                // 窗台
                ctx.beginPath()
                ctx.moveTo(s * 0.1, s * 0.84)
                ctx.lineTo(s * 0.9, s * 0.84)
                ctx.stroke()
                break

            case "moon":
                // 月牙：用两个圆弧相减
                ctx.beginPath()
                ctx.arc(s * 0.46, s * 0.5, s * 0.28, 0, Math.PI * 2)
                ctx.fill()
                // 用背景色覆盖形成月牙
                ctx.globalCompositeOperation = "destination-out"
                ctx.beginPath()
                ctx.arc(s * 0.6, s * 0.44, s * 0.24, 0, Math.PI * 2)
                ctx.fill()
                ctx.globalCompositeOperation = "source-over"
                break

            case "door":
                // 门框
                ctx.beginPath()
                ctx.moveTo(s * 0.26, s * 0.86)
                ctx.lineTo(s * 0.26, s * 0.16)
                ctx.lineTo(s * 0.74, s * 0.16)
                ctx.lineTo(s * 0.74, s * 0.86)
                ctx.stroke()
                // 门板（稍微内缩）
                ctx.strokeRect(s * 0.32, s * 0.22, s * 0.36, s * 0.58)
                // 门把手
                ctx.beginPath()
                ctx.arc(s * 0.6, s * 0.54, s * 0.035, 0, Math.PI * 2)
                ctx.fill()
                // 地面线
                ctx.beginPath()
                ctx.moveTo(s * 0.18, s * 0.86)
                ctx.lineTo(s * 0.82, s * 0.86)
                ctx.stroke()
                break

            case "sun":
                // 太阳：中心圆 + 射线
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.5, s * 0.14, 0, Math.PI * 2)
                ctx.stroke()
                for (let i = 0; i < 8; i++) {
                    const a = i * Math.PI / 4
                    ctx.beginPath()
                    ctx.moveTo(s * 0.5 + Math.cos(a) * s * 0.2, s * 0.5 + Math.sin(a) * s * 0.2)
                    ctx.lineTo(s * 0.5 + Math.cos(a) * s * 0.34, s * 0.5 + Math.sin(a) * s * 0.34)
                    ctx.stroke()
                }
                break

            case "fan":
                // 风扇：中心圆 + 三片叶片
                const fanCx = s * 0.5
                const fanCy = s * 0.5
                const fanCenterR = s * 0.07
                ctx.beginPath()
                ctx.arc(fanCx, fanCy, fanCenterR, 0, Math.PI * 2)
                ctx.stroke()
                // 三片叶片，用贝塞尔曲线画出弧形叶片
                for (let i = 0; i < 3; i++) {
                    const ba = i * Math.PI * 2 / 3 - Math.PI / 2
                    const tipX = fanCx + Math.cos(ba) * s * 0.32
                    const tipY = fanCy + Math.sin(ba) * s * 0.32
                    const perpA = ba + Math.PI / 2
                    ctx.beginPath()
                    ctx.moveTo(fanCx + Math.cos(ba) * fanCenterR, fanCy + Math.sin(ba) * fanCenterR)
                    ctx.quadraticCurveTo(
                        fanCx + Math.cos(ba) * s * 0.2 + Math.cos(perpA) * s * 0.12,
                        fanCy + Math.sin(ba) * s * 0.2 + Math.sin(perpA) * s * 0.12,
                        tipX, tipY
                    )
                    ctx.quadraticCurveTo(
                        fanCx + Math.cos(ba) * s * 0.2 - Math.cos(perpA) * s * 0.06,
                        fanCy + Math.sin(ba) * s * 0.2 - Math.sin(perpA) * s * 0.06,
                        fanCx + Math.cos(ba) * fanCenterR, fanCy + Math.sin(ba) * fanCenterR
                    )
                    ctx.fill()
                }
                break

            default:
                // 问号占位
                ctx.strokeRect(s * 0.2, s * 0.2, s * 0.6, s * 0.6)
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.46, s * 0.1, Math.PI * 1.2, Math.PI * 0.1)
                ctx.stroke()
                ctx.beginPath()
                ctx.arc(s * 0.5, s * 0.66, s * 0.025, 0, Math.PI * 2)
                ctx.fill()
                break
            }
        }
        Component.onCompleted: requestPaint()
    }
}