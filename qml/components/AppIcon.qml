pragma ComponentBehavior: Bound

import QtQuick
import SmartHomePanel

Text {
    id: root
    property string glyph: ""
    property int iconSize: 24

    width: iconSize + 4
    height: iconSize + 4
    text: glyph
    font.pixelSize: iconSize
    font.family: Theme.iconFont
    font.hintingPreference: Font.PreferNoHinting
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    renderType: Text.NativeRendering
    style: Text.Normal
    styleColor: "transparent"
}
