pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import SmartHomePanel

Item {
    anchors.fill: parent

    property var keyboardHost: null
    property var presentKeyboard: null

    function openKeyboard(field) {
        if (presentKeyboard) {
            presentKeyboard(field)
            return
        }
        if (!keyboardHost)
            return
        keyboardHost.targetField = field
        keyboardHost.keyboardVisible = true
    }

    Component.onCompleted: rulesEditor.text = SceneService.loadAutomationJson()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.gutter
        spacing: Theme.gutter

        Text {
            text: "场景"
            font.pixelSize: 18
            font.bold: true
            color: Theme.textPrimary
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 4
            columnSpacing: Theme.gutter
            rowSpacing: Theme.gutter

            Repeater {
                model: SceneService
                delegate: SceneCard {
                    required property int index
                    required property string sceneId
                    required property string name
                    required property string description

                    Layout.preferredWidth: Theme.sceneCardW
                    Layout.preferredHeight: 96
                    sceneIndex: index
                    sceneId: sceneId
                    sceneName: name
                    sceneDesc: description
                    onActivated: SceneService.runScene(index)
                }
            }
        }

        CardContainer {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 14
                spacing: 8

                Text {
                    text: "自动化规则引擎"
                    font.pixelSize: 16
                    font.bold: true
                    color: Theme.textPrimary
                }

                Text {
                    text: AutomationService.lastRunSummary
                    font.pixelSize: 11
                    color: Theme.textSecondary
                }

                Row {
                    spacing: 10
                    RoundSwitch {
                        checked: AutomationService.enabled
                        switchWidth: 56
                        switchHeight: 30
                        onToggled: AutomationService.enabled = checked
                    }
                    Text {
                        text: "启用规则"
                        font.pixelSize: 13
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true

                    readonly property bool scrollEnabled: !(keyboardHost && keyboardHost.keyboardVisible)

                    Flickable {
                        id: rulesFlick
                        anchors.fill: parent
                        clip: true
                        interactive: parent.scrollEnabled
                        boundsBehavior: Flickable.StopAtBounds
                        flickableDirection: Flickable.VerticalFlick
                        contentWidth: width
                        contentHeight: Math.max(height, rulesEditor.implicitHeight + 12)

                        ScrollBar.vertical: ScrollBar {
                            policy: rulesFlick.contentHeight > rulesFlick.height
                                    ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
                        }

                        TextArea {
                            id: rulesEditor
                            width: rulesFlick.width
                            wrapMode: TextArea.Wrap
                            font.family: Theme.fontFamilyMono
                            font.pixelSize: 12
                            selectByMouse: true

                            TapHandler {
                                onTapped: {
                                    rulesEditor.forceActiveFocus()
                                    openKeyboard(rulesEditor)
                                }
                            }
                        }
                    }
                }

                Row {
                    spacing: 8
                    Layout.alignment: Qt.AlignRight
                    ModernButton {
                        text: "立即执行"
                        tone: "secondary"
                        onClicked: AutomationService.evaluateNow()
                    }
                    ModernButton {
                        text: "保存并加载"
                        tone: "primary"
                        onClicked: SceneService.saveAutomation(rulesEditor.text)
                    }
                }
            }
        }
    }
}
