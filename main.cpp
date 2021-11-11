#include <QApplication>
#include <QQmlApplicationEngine>

#include <QLocale>
#include <QTranslator>

#include "QDebug"
#include "QQmlContext"
#include "mywidget.h"



int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif

    QApplication app(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "ServerICMP_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            app.installTranslator(&translator);
            break;
        }
    }

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);


    myWidget *WidgetSample = new myWidget;
   // WidgetSample->show();


   // qDebug()<<engine.rootContext();
//   // engine.setContextForObject()

//    // QStringListModel modelData;
     QQmlContext *context = engine.rootContext();
     context->setContextProperty("myText", 342);
     context->setContextProperty("appCore", WidgetSample);
     context->setContextProperty("myModel", WidgetSample->pmodel);
     context->setContextProperty("myModelData", WidgetSample->currentIP);
     context->setContextProperty("myWidget", WidgetSample);
     context->setContextProperty("myLIST", WidgetSample->lst);

    engine.load(url);
    return app.exec();
}
