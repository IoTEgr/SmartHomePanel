pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

/** 紧凑 QWERTY 键盘；各行左对齐；仅顶部中间条可拖动 */
Item {
    id: root
    property var targetField: null
    property bool keyboardVisible: false
    property bool shiftOn: false

    readonly property int keyH: 36
    readonly property int keyGap: 3
    readonly property int rowInnerW: 478

    width: rowInnerW + 16
    height: 34 + 5 * keyH + 4 * keyGap + 16
    z: 900
    visible: keyboardVisible
    x: Math.max(4, ((parent ? parent.width : 1024) - width) / 2)
    y: Math.max(48, ((parent ? parent.height : 600) - height - 72))

    function rowUnit(weights) {
        let sum = 0
        for (let i = 0; i < weights.length; ++i)
            sum += weights[i]
        const gaps = (weights.length - 1) * keyGap
        return (rowInnerW - gaps) / sum
    }

    function insertText(t) {
        if (!targetField)
            return
        const ch = (shiftOn && t.length === 1 && t >= "a" && t <= "z") ? t.toUpperCase() : t
        const pos = targetField.cursorPosition >= 0 ? targetField.cursorPosition : targetField.text.length
        targetField.text = targetField.text.slice(0, pos) + ch + targetField.text.slice(pos)
        targetField.cursorPosition = pos + ch.length
        if (shiftOn && t.length === 1 && t >= "a" && t <= "z")
            shiftOn = false
    }

    function backspace() {
        if (!targetField || targetField.text.length === 0)
            return
        const pos = targetField.cursorPosition > 0 ? targetField.cursorPosition : targetField.text.length
        if (pos <= 0)
            return
        targetField.text = targetField.text.slice(0, pos - 1) + targetField.text.slice(pos)
        targetField.cursorPosition = pos - 1
    }

    function closeKeyboard() {
        keyboardVisible = false
        shiftOn = false
        if (targetField && targetField.focus)
            targetField.focus = false
    }

    function handleKey(label) {
        if (label === "⌫")
            backspace()
        else if (label === "⇧")
            shiftOn = !shiftOn
        else if (label === "↵")
            insertText("\n")
        else if (label === "空格")
            insertText(" ")
        else
            insertText(label)
    }

    component KeyBtn: Rectangle {
        property string keyLabel: ""
        property real keyWidth: 34
        property bool accentKey: false

        width: keyWidth
        height: root.keyH
        radius: 5
        color: keyTap.pressed ? "#C8D4E4" : (accentKey ? "#E0E8F2" : "#FFFFFF")
        border.color: "#D0D8E4"
        border.width: 1

        Text {
            anchors.centerIn: parent
            text: keyLabel
            font.pixelSize: keyLabel.length > 1 ? 11 : 14
            font.bold: keyLabel === "⇧" && root.shiftOn
            color: Theme.textPrimary
        }

        TapHandler {
            id: keyTap
            onTapped: root.handleKey(keyLabel)
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: 12
        color: "#F2F4F8"
        border.color: "#C8D0DC"
        border.width: 1
    }

    Rectangle {
        z: 100
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 6
        anchors.rightMargin: 6
        width: 54
        height: 26
        radius: 5
        color: closeTap.pressed ? "#D0D8E4" : "#FFFFFF"
        border.color: "#A0A8B8"
        border.width: 1

        Text {
            anchors.centerIn: parent
            text: "关闭"
            font.pixelSize: 11
            font.bold: true
            color: Theme.textPrimary
        }

        TapHandler {
            id: closeTap
            onTapped: root.closeKeyboard()
        }
    }

    Column {
        anchors.fill: parent
        anchors.margins: 8
        spacing: keyGap

        Item {
            width: rowInnerW
            height: 28
            anchors.horizontalCenter: parent.horizontalCenter

            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(200, rowInnerW - 80)
                height: parent.height
                radius: 6
                color: "#E8ECF2"

                Text {
                    anchors.centerIn: parent
                    text: "━━ 拖动 ━━"
                    font.pixelSize: 10
                    color: Theme.textSecondary
                }

                DragHandler {
                    target: root
                }
            }
        }

        Item {
            width: rowInnerW
            height: keyH
            anchors.horizontalCenter: parent.horizontalCenter
            Row {
                anchors.left: parent.left
                spacing: keyGap
                Repeater {
                    model: ["`","1","2","3","4","5","6","7","8","9","0","-","="]
                    delegate: KeyBtn {
                        required property string modelData
                        keyLabel: modelData
                        keyWidth: rowUnit(Array(13).fill(1))
                    }
                }
            }
        }

        Item {
            width: rowInnerW
            height: keyH
            anchors.horizontalCenter: parent.horizontalCenter
            Row {
                anchors.left: parent.left
                spacing: keyGap
                Repeater {
                    model: ["q","w","e","r","t","y","u","i","o","p","[","]"]
                    delegate: KeyBtn {
                        required property string modelData
                        keyLabel: modelData
                        keyWidth: rowUnit(Array(12).fill(1))
                    }
                }
            }
        }

        Item {
            width: rowInnerW
            height: keyH
            anchors.horizontalCenter: parent.horizontalCenter
            Row {
                anchors.left: parent.left
                spacing: keyGap
                Repeater {
                    model: ["a","s","d","f","g","h","j","k","l",";","'"]
                    delegate: KeyBtn {
                        required property string modelData
                        keyLabel: modelData
                        keyWidth: rowUnit(Array(11).fill(1))
                    }
                }
            }
        }

        Item {
            width: rowInnerW
            height: keyH
            anchors.horizontalCenter: parent.horizontalCenter
            Row {
                anchors.left: parent.left
                spacing: keyGap
                Repeater {
                    model: [
                        { l: "⇧", w: 1.25, accent: true },
                        { l: "z", w: 1 },
                        { l: "x", w: 1 },
                        { l: "c", w: 1 },
                        { l: "v", w: 1 },
                        { l: "b", w: 1 },
                        { l: "n", w: 1 },
                        { l: "m", w: 1 },
                        { l: ",", w: 1 },
                        { l: ".", w: 1 },
                        { l: "⌫", w: 1.3, accent: true }
                    ]
                    delegate: KeyBtn {
                        required property var modelData
                        keyLabel: modelData.l
                        keyWidth: rowUnit([1.25,1,1,1,1,1,1,1,1,1,1.3]) * modelData.w
                        accentKey: modelData.accent === true
                    }
                }
            }
        }

        Item {
            width: rowInnerW
            height: keyH
            anchors.horizontalCenter: parent.horizontalCenter
            Row {
                anchors.left: parent.left
                spacing: keyGap
                Repeater {
                    model: [
                        { l: "{", w: 1 },
                        { l: "}", w: 1 },
                        { l: "\\", w: 1 },
                        { l: "\"", w: 1 },
                        { l: ":", w: 1 },
                        { l: "/", w: 1 },
                        { l: "空格", w: 2.6, accent: true },
                        { l: "↵", w: 1.2, accent: true }
                    ]
                    delegate: KeyBtn {
                        required property var modelData
                        keyLabel: modelData.l
                        keyWidth: rowUnit([1,1,1,1,1,1,2.6,1.2]) * modelData.w
                        accentKey: modelData.accent === true
                    }
                }
            }
        }
    }
}
