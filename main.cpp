#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickRenderControl>
#include <QOpenGLContext>
#include <QQuickGraphicsDevice>
#include <QDebug>
#include <QOffscreenSurface>


int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("contexttest", "Main");


    {
        QOpenGLContext sharedContext;
        QSurfaceFormat fmt;
        fmt.setDepthBufferSize(24);
        fmt.setStencilBufferSize(8);
        fmt.setVersion(4, 5);
        fmt.setProfile(QSurfaceFormat::CoreProfile);

        sharedContext.setFormat(fmt);

        if (sharedContext.create()) {
            qInfo() << "sharedContext created!";
        } else {
            qCritical() << "Failed to create sharedContext";
        }

        qInfo() << "sharedContext is valid:" << sharedContext.isValid();




        QOpenGLContext testContext;
        testContext.setFormat(fmt);
        testContext.setShareContext(&sharedContext);


        if (testContext.create()) {
            qInfo() << "testContext created";
        } else {
            qCritical() << "Failed to create testContext";
        }

        qInfo() << "testContext is valid:" << testContext.isValid();


        QQuickRenderControl *renderControl = new QQuickRenderControl;
        QQuickWindow *window = new QQuickWindow(renderControl); // this window will never be shown on-screen

        QQuickGraphicsDevice dev = QQuickGraphicsDevice::fromOpenGLContext(&testContext);
        qInfo() << "Created device. Is null = " << dev.isNull();

        qInfo() << "====== Calling setGraphicsDevice =======";

        window->setGraphicsDevice(dev);

        qInfo() << "====== Calling initialize =======";

        renderControl->initialize();
    }

    return app.exec();
}
