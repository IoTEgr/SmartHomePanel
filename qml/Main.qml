pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import SmartHomePanel

ApplicationWindow {
    id: window
    visibility: Window.FullScreen
    flags: Qt.Window | Qt.FramelessWindowHint
    color: Theme.background
    font.pixelSize: 16
    title: qsTr("智能家居控制面板")

    property int currentPage: 0
    property bool navShown: true
    property bool navBarVisible: CameraService.fullscreenIndex < 0

    property bool monitorPageCached: false
    property bool devicesPageCached: false
    property bool scenesPageCached: false
    property bool settingsPageCached: false

    function touchActivity() {
        if (!navBarVisible || floatKeyboard.keyboardVisible)
            return
        navShown = true
        navIdleTimer.restart()
    }

    function startBackgroundLoading() {
        LogService.info("后台: 加载天气、音乐")
        WeatherService.refresh()
        MusicService.refreshPlaylist()
    }

    function presentKeyboard(field) {
        floatKeyboard.targetField = field
        floatKeyboard.keyboardVisible = true
        navShown = false
        navIdleTimer.stop()
    }

    Component.onCompleted: {
        if (Screen.width > 0 && Screen.height > 0) {
            width = Screen.width
            height = Screen.height
        }
        showFullScreen()
        touchActivity()
        bgLoadTimer.start()
    }

    Timer {
        id: bgLoadTimer
        interval: 0
        repeat: false
        onTriggered: window.startBackgroundLoading()
    }

    Timer {
        id: navIdleTimer
        interval: 10000
        repeat: false
        onTriggered: {
            if (!floatKeyboard.keyboardVisible)
                window.navShown = false
        }
    }

    FloatingKeyboard {
        id: floatKeyboard
        parent: window.contentItem
        z: 900
    }

    CameraStreamController {
        id: cameraStream
        parent: window.contentItem
        z: 0
    }

    Item {
        id: pageHost
        anchors.fill: parent

        Component { id: homePageComp; HomePage {} }
        Component {
            id: monitorPageComp
            MonitorPage {
                streamCtrl: cameraStream
            }
        }
        Component { id: devicesPageComp; DevicesPage {} }
        Component { id: scenesPageComp; ScenesPage {} }
        Component { id: settingsPageComp; SettingsPage {} }

        Loader {
            id: homeLoader
            anchors.fill: parent
            active: true
            visible: window.currentPage === 0
            z: visible ? 1 : 0
            sourceComponent: homePageComp
        }

        Loader {
            id: monitorLoader
            anchors.fill: parent
            active: window.currentPage === 1 || window.monitorPageCached
            visible: window.currentPage === 1
            z: visible ? 1 : 0
            sourceComponent: monitorPageComp
            onLoaded: {
                window.monitorPageCached = true
                if (item) {
                    item.streamCtrl = cameraStream
                    item.pageActive = monitorLoader.visible
                }
            }
            onVisibleChanged: {
                if (item) {
                    item.streamCtrl = cameraStream
                    item.pageActive = monitorLoader.visible
                }
            }
        }

        Loader {
            id: devicesLoader
            anchors.fill: parent
            active: window.currentPage === 2 || window.devicesPageCached
            visible: window.currentPage === 2
            z: visible ? 1 : 0
            sourceComponent: devicesPageComp
            onLoaded: window.devicesPageCached = true
        }

        Loader {
            id: scenesLoader
            anchors.fill: parent
            active: window.currentPage === 3 || window.scenesPageCached
            visible: window.currentPage === 3
            z: visible ? 1 : 0
            sourceComponent: scenesPageComp
            onLoaded: {
                window.scenesPageCached = true
                bindScenesPage(item)
            }
            onVisibleChanged: bindScenesPage(item)
        }

        Loader {
            id: settingsLoader
            anchors.fill: parent
            active: window.currentPage === 4 || window.settingsPageCached
            visible: window.currentPage === 4
            z: visible ? 1 : 0
            sourceComponent: settingsPageComp
            onLoaded: {
                window.settingsPageCached = true
                bindSettingsPage(item)
            }
            onVisibleChanged: bindSettingsPage(item)
        }
    }

    function bindScenesPage(page) {
        if (!page)
            return
        page.keyboardHost = floatKeyboard
        page.presentKeyboard = window.presentKeyboard
    }

    function bindSettingsPage(page) {
        if (!page)
            return
        page.pageActive = settingsLoader.visible
        page.keyboardHost = floatKeyboard
        page.presentKeyboard = window.presentKeyboard
    }

    MouseArea {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: navBar.top
        z: 50
        enabled: !floatKeyboard.keyboardVisible && window.navBarVisible
        propagateComposedEvents: true
        onPressed: function (mouse) {
            window.touchActivity()
            mouse.accepted = false
        }
    }

    BottomNavBar {
        id: navBar
        z: 500
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: (window.navBarVisible && window.navShown && !floatKeyboard.keyboardVisible)
                              ? Theme.navBottomMargin
                              : -(height + Theme.navBottomMargin + 16)
        visible: window.navBarVisible && !floatKeyboard.keyboardVisible
        opacity: window.navShown ? 1 : 0.92

        Behavior on anchors.bottomMargin {
            NumberAnimation { duration: 320; easing.type: Easing.InOutCubic }
        }
        Behavior on opacity {
            NumberAnimation { duration: 280 }
        }

        onTabSelected: function (index) {
            window.currentPage = index
            window.touchActivity()
        }
    }

    Connections {
        target: window
        function onCurrentPageChanged() {
            navBar.currentIndex = window.currentPage
            if (window.currentPage !== 3 && window.currentPage !== 4)
                floatKeyboard.closeKeyboard()
            else
                window.touchActivity()
        }
    }

    DynamicIsland {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        anchors.topMargin: 10
        z: 100
    }

    PerformanceHud {
        parent: window.contentItem
    }

    Connections {
        target: NtpService
        function onSyncError(message: string) {
            LogService.warn("NTP 同步失败: " + message)
        }
    }
}
