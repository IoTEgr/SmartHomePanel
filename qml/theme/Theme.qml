pragma Singleton
import QtQuick

QtObject {
    readonly property int windowWidth: 1024
    readonly property int windowHeight: 600
    readonly property int navHeight: 68
    readonly property int navBarWidth: 372
    readonly property int navBottomMargin: 7
    readonly property int gutter: 12
    readonly property int cardRadius: 18
    /** 监控卡片：画面上方留白，露出白底圆角 */
    readonly property int monitorVideoTopInset: 12
    readonly property int monitorVideoSideInset: 10
    readonly property int monitorLabelHeight: 48
    /** 监控卡片阴影外扩，Grid 单元需留出此边距 */
    readonly property int monitorTileShadowPad: 8

    readonly property int pageHeight: windowHeight
    readonly property int homeGridW: windowWidth - gutter * 2
    readonly property int homeGridH: windowHeight - gutter * 2
    readonly property int homeCellW: Math.floor((homeGridW - gutter) / 2)
    readonly property int homeCellH: Math.floor((homeGridH - gutter) / 2)

    readonly property int settingsTopH: 156
    readonly property int settingsLogMinH: 200
    readonly property int gridCols4: 4
    readonly property int sceneCardW: Math.floor((windowWidth - gutter * 5) / 4)
    readonly property int deviceCardW: Math.floor((windowWidth - gutter * 5) / 4)

    readonly property color background: "#F2F4F8"
    readonly property color card: "#FFFFFF"
    readonly property color textPrimary: "#1A1D23"
    readonly property color textSecondary: "#7A8499"
    readonly property color accent: "#007AFF"
    readonly property color accentSoft: "#E8F2FF"
    readonly property color shadow: "#1A000000"
    readonly property color navGlass: "#F8FAFF"

    readonly property string fontFamily: Qt.application.font.family
    readonly property string fontFamilyMono: "DejaVu Sans Mono"

    readonly property string iconFont: _iconFontResolved

    property string _iconFontResolved: fontFamily

    Component.onCompleted: {
        const candidates = ["Noto Color Emoji", "Noto Emoji", "Symbola", "Segoe UI Emoji", "Apple Color Emoji"]
        const families = Qt.fontFamilies()
        for (let i = 0; i < candidates.length; ++i) {
            if (families.indexOf(candidates[i]) >= 0) {
                _iconFontResolved = candidates[i]
                return
            }
        }
    }
}
