#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QFont>
#include <QDebug>
#include "core/AppContext.h"

static void setupEmbeddedFont(QGuiApplication &app)
{
    QFont uiFont;
    uiFont.setFamilies({
        QStringLiteral("Noto Sans CJK SC"),
        QStringLiteral("WenQuanYi Micro Hei"),
        QStringLiteral("Liberation Sans"),
        QStringLiteral("DejaVu Sans"),
    });
    uiFont.setPixelSize(14);
    app.setFont(uiFont);
}

static void configureDisplayEnvironment()
{
    // 树莓派 eglfs：单线程渲染循环 + 关闭抗锯齿，减轻 GPU 压力
    qputenv("QSG_RENDER_LOOP", QByteArray("basic"));
    qputenv("QSG_ANTIALIASING", QByteArray("false"));
    if (!qEnvironmentVariableIsSet("QT_QUICK_BACKEND"))
        qputenv("QT_QUICK_BACKEND", QByteArray("rhi"));
    if (!qEnvironmentVariableIsSet("QSG_RHI_BACKEND"))
        qputenv("QSG_RHI_BACKEND", QByteArray("opengl"));
    if (!qEnvironmentVariableIsSet("DISPLAY")) {
        if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM"))
            qputenv("QT_QPA_PLATFORM", QByteArray("eglfs"));
        if (!qEnvironmentVariableIsSet("QT_OPENGL"))
            qputenv("QT_OPENGL", QByteArray("es2"));
        if (!qEnvironmentVariableIsSet("QT_QPA_EGLFS_ALWAYS_SET_MODE"))
            qputenv("QT_QPA_EGLFS_ALWAYS_SET_MODE", QByteArray("1"));
        if (!qEnvironmentVariableIsSet("QT_QPA_EGLFS_VSYNC"))
            qputenv("QT_QPA_EGLFS_VSYNC", QByteArray("1"));
        if (!qEnvironmentVariableIsSet("QT_QPA_GENERIC_PLUGINS"))
            qputenv("QT_QPA_GENERIC_PLUGINS", QByteArray("evdevtouch"));
    }
}

static void configureMediaEnvironment()
{
    qputenv("QT_MEDIA_BACKEND", QByteArray("gstreamer"));
    qputenv("GST_DEBUG", QByteArray("0"));
    qputenv("GST_REGISTRY_FORK", QByteArray("no"));
    qputenv("GST_RTSP_LATENCY", QByteArray("100"));
    qputenv("GST_RTSP_LOWER_TRANS", QByteArray("tcp"));
    qputenv("GST_RTSP_PROTOCOLS", QByteArray("tcp"));
    qputenv("GST_GL_PLATFORM", QByteArray("egl"));
    qputenv("GST_GL_API", QByteArray("gles2"));
    if (!qEnvironmentVariableIsSet("QT_GSTREAMER_USE_PLAYBIN3"))
        qputenv("QT_GSTREAMER_USE_PLAYBIN3", QByteArray("1"));
    qputenv("QT_LOGGING_RULES", QByteArray("qt.multimedia.*=false"));
    // 视频优先 Pi 硬解 v4l2h264dec；若见 “initial frames were not dequeued” 见 deploy/pi-hwdecode.md
    qputenv("GST_PLUGIN_FEATURE_RANK",
            QByteArray("v4l2h264dec:MAX,avdec_h264:SECONDARY,alsasink:MAX,pulseaudio:NONE"));
}

int main(int argc, char *argv[])
{
    configureDisplayEnvironment();
    configureMediaEnvironment();

    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
        Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    QGuiApplication app(argc, argv);
    setupEmbeddedFont(app);
    app.setOrganizationName(QStringLiteral("SmartHome"));
    app.setOrganizationDomain(QStringLiteral("smarthome.local"));
    app.setApplicationName(QStringLiteral("SmartHomePanel"));

    QQmlApplicationEngine engine;
    AppContext::instance().initialize(&engine);
    AppContext::instance().registerQmlTypes();

    engine.loadFromModule(QStringLiteral("SmartHomePanel"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty()) {
        qCritical() << "无法加载内嵌 QML";
        AppContext::instance().shutdown();
        return -1;
    }

    const int code = QCoreApplication::exec();
    AppContext::instance().shutdown();
    return code;
}
