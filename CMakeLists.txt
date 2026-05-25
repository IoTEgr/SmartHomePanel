cmake_minimum_required(VERSION 3.16)

project(SmartHomePanel VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.10 REQUIRED COMPONENTS Quick Network Multimedia Sql Mqtt)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED libgpiod>=2.0)
find_library(GPIOD_LIB gpiod PATHS ${GPIOD_LIBRARY_DIRS} NO_DEFAULT_PATH)
if(NOT GPIOD_LIB)
    find_library(GPIOD_LIB gpiod REQUIRED)
endif()
message(STATUS "libgpiod ${GPIOD_VERSION} → ${GPIOD_LIB}")
set(SMARTHOME_GPIOD_V2 1)

qt_standard_project_setup(REQUIRES 6.10)

set(CPP_SOURCES
    main.cpp
    src/core/AppContext.h              src/core/AppContext.cpp
    src/core/ServiceDiagnostics.h      src/core/ServiceDiagnostics.cpp
    src/hardware/Dht11Reader.h         src/hardware/Dht11Reader.cpp
    src/hardware/Dht11Worker.h         src/hardware/Dht11Worker.cpp
    src/hardware/GpioLine.h            src/hardware/GpioLine.cpp
    src/hardware/LightLevelReader.h    src/hardware/LightLevelReader.cpp
    src/hardware/PwmController.h       src/hardware/PwmController.cpp
    src/devices/IDevice.h              src/devices/IDevice.cpp
    src/devices/DeviceFactory.h        src/devices/DeviceFactory.cpp
    src/devices/GpioRelayDevice.h      src/devices/GpioRelayDevice.cpp
    src/devices/GpioLightDevice.h      src/devices/GpioLightDevice.cpp
    src/devices/LightSensorDevice.h    src/devices/LightSensorDevice.cpp
    src/devices/ServoWindowDevice.h    src/devices/ServoWindowDevice.cpp
    src/devices/MqttAliyunDevice.h     src/devices/MqttAliyunDevice.cpp
    src/services/NtpService.h            src/services/NtpService.cpp
    src/services/CpuMonitorService.h     src/services/CpuMonitorService.cpp
    src/services/WeatherService.h        src/services/WeatherService.cpp
    src/services/Dht11Service.h          src/services/Dht11Service.cpp
    src/services/MusicPlayerService.h    src/services/MusicPlayerService.cpp
    src/services/CameraService.h         src/services/CameraService.cpp
    src/services/DeviceManagerService.h  src/services/DeviceManagerService.cpp
    src/services/SceneService.h          src/services/SceneService.cpp
    src/services/SettingsService.h       src/services/SettingsService.cpp
    src/services/WifiService.h           src/services/WifiService.cpp
    src/services/MqttBridgeService.h     src/services/MqttBridgeService.cpp
    src/services/OtaUpdateService.h      src/services/OtaUpdateService.cpp
    src/services/LogService.h            src/services/LogService.cpp
    src/services/AiAssistantService.h    src/services/AiAssistantService.cpp
    src/services/AutomationEngine.h      src/services/AutomationEngine.cpp
)

qt_add_executable(appSmartHomePanel ${CPP_SOURCES})

# 仅打包天气图标，避免把旧工程大量 PNG 打进二进制
file(GLOB ALL_RES CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    qml/assets/icons/type/*.png
)

set(QML_FILES
    qml/Main.qml
    qml/theme/Theme.qml
    qml/components/CardContainer.qml
    qml/components/BottomNavBar.qml
    qml/components/ClockPanel.qml
    qml/components/CpuGauge.qml
    qml/components/WeatherCard.qml
    qml/components/ClimateCard.qml
    qml/components/MusicPlayerCard.qml
    qml/components/CameraThumbnail.qml
    qml/components/CameraStreamController.qml
    qml/components/DeviceCard.qml
    qml/components/SceneCard.qml
    qml/components/DynamicIsland.qml
    qml/components/AddCameraDialog.qml
    qml/components/PerformanceHud.qml
    qml/components/AppIcon.qml
    qml/components/UiIcon.qml
    qml/components/WifiSignalIcon.qml
    qml/components/ClimateGauge.qml
    qml/components/ClimateHistoryChart.qml
    qml/components/RoundSwitch.qml
    qml/components/WifiConnectDialog.qml
    qml/components/ModernButton.qml
    qml/components/FloatingKeyboard.qml
    qml/pages/HomePage.qml
    qml/pages/MonitorPage.qml
    qml/pages/DevicesPage.qml
    qml/pages/ScenesPage.qml
    qml/pages/SettingsPage.qml
)

set_source_files_properties(qml/theme/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(appSmartHomePanel
    URI SmartHomePanel
    VERSION 1.0
    QML_FILES ${QML_FILES}
    RESOURCES ${ALL_RES}
)

qt_import_qml_plugins(appSmartHomePanel)

target_link_libraries(appSmartHomePanel PRIVATE
    Qt6::Quick Qt6::Network Qt6::Multimedia Qt6::Sql Qt6::Mqtt
    ${GPIOD_LIB}
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_link_options(appSmartHomePanel PRIVATE -Wl,--strip-all)
endif()

target_compile_definitions(appSmartHomePanel PRIVATE HAVE_QT_MQTT)
if(SMARTHOME_GPIOD_V2)
    target_compile_definitions(appSmartHomePanel PRIVATE SMARTHOME_GPIOD_V2=1)
endif()

target_include_directories(appSmartHomePanel PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hardware
    ${CMAKE_CURRENT_SOURCE_DIR}/src/services
    ${CMAKE_CURRENT_SOURCE_DIR}/src/devices
    ${GPIOD_INCLUDE_DIRS}
)

install(TARGETS appSmartHomePanel RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
