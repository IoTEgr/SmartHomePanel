pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import SmartHomePanel

Dialog {
    id: dlg
    property string targetSsid: ""
    modal: true
    anchors.centerIn: parent
    width: Math.min(420, parent ? parent.width - 48 : 420)

    onOpened: pwdField.text = ""
    onClosed: pwdField.text = ""

    background: Rectangle {
        radius: 16
        color: Theme.card
    }

    header: Item {
        implicitHeight: 52
        Text {
            anchors.centerIn: parent
            text: "连接 WiFi"
            font.pixelSize: 18
            font.bold: true
            color: Theme.textPrimary
        }
    }

    contentItem: ColumnLayout {
        spacing: 12
        Text {
            Layout.fillWidth: true
            text: dlg.targetSsid
            font.pixelSize: 16
            font.bold: true
            color: Theme.textPrimary
            elide: Text.ElideRight
        }
        TextField {
            id: pwdField
            Layout.fillWidth: true
            placeholderText: "WiFi 密码"
            echoMode: TextInput.Password
            focus: true
        }
    }

    footer: DialogButtonBox {
        Button {
            text: "取消"
            DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
            onClicked: dlg.close()
        }
        Button {
            text: "连接"
            DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            highlighted: true
            onClicked: {
                WifiService.connectNetwork(dlg.targetSsid, pwdField.text)
                dlg.close()
            }
        }
    }
}
