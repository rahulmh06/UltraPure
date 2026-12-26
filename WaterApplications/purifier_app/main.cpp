#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "csession.h"

int main(int argc, char *argv[])
{
    // qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    CSession *instance = CSession::instance();
    CSession::instance()->start(argc, argv);
    engine.rootContext()->setContextProperty("app", instance);
    engine.rootContext()->setContextProperty("conductivity", &instance->conductivity_);
    engine.rootContext()->setContextProperty("level", &instance->level_);
    engine.rootContext()->setContextProperty("t2control", &instance->t2_control_);
    engine.rootContext()->setContextProperty("sysenable", &instance->sys_enable_);
    engine.rootContext()->setContextProperty("alarm", &instance->alarm_);

    const QUrl url(QStringLiteral("qrc:/main.qml"));

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    QObject::connect(&engine, &QQmlApplicationEngine::destroyed,[instance]{
        instance->finish();
    });

    engine.load(url);

    return app.exec();
}
