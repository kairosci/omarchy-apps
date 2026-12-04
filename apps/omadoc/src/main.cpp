// Omadoc — read PDFs and fill AcroForm fields in an Omarchy-themed window.

#include <QGuiApplication>
#include <QFont>
#include <QIcon>
#include <QKeySequence>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QQuickStyle>
#include <QTimer>
#include <QUrl>

#include "backend.h"
#include "portalfilepicker.h"
#include "pageprovider.h"
#include "theme.h"
#include "translator.h"

int main(int argc, char *argv[]) {
    qputenv("QT_QPA_PLATFORMTHEME", "generic");
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("omadoc"));
    app.setDesktopFileName(QStringLiteral("omadoc"));
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("omadoc")));
    app.setOrganizationName(QStringLiteral("Omacom"));
    app.setOrganizationDomain(QStringLiteral("omacom.io"));

    QQuickStyle::setStyle(QStringLiteral("Material"));
    Translator translator;
    app.installTranslator(&translator);

    Theme theme;
    theme.followSystemFont();
    const auto applyFont = [&app, &theme] {
        QFont font = app.font();
        font.setFamily(theme.fontFamily());
        app.setFont(font);
    };
    applyFont();
    QObject::connect(&theme, &Theme::fontChanged, &app, applyFont);
    auto *pages = new PageProvider();
    auto *filePicker = new PortalFilePicker(&app);
    Backend backend(pages, filePicker, &app);

    QQmlApplicationEngine engine;
    engine.addImageProvider(QStringLiteral("pages"), pages);
    QObject::connect(&translator, &Translator::changed, &engine, &QQmlEngine::retranslate);
    engine.rootContext()->setContextProperty(QStringLiteral("translator"), &translator);
    engine.rootContext()->setContextProperty(QStringLiteral("theme"), &theme);
    engine.rootContext()->setContextProperty(QStringLiteral("backend"), &backend);
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    const QStringList args = app.arguments();
    if (args.size() > 1 && !args.at(1).startsWith(QLatin1Char('-')))
        backend.openFile(QUrl::fromLocalFile(args.at(1)));

    // `omarchy agent look app` launches the window offscreen, presses optional
    // shortcuts, captures it, and exits without needing a running compositor.
    if (const QString shot = qEnvironmentVariable("OMARCHY_LOOK_SCREENSHOT"); !shot.isEmpty()) {
        const QStringList size = qEnvironmentVariable("OMARCHY_LOOK_SIZE").split('x');
        if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst()); window && size.size() == 2)
            window->resize(size[0].toInt(), size[1].toInt());
        const QStringList keys = qEnvironmentVariable("OMARCHY_LOOK_KEYS").split(' ', Qt::SkipEmptyParts);
        for (int i = 0; i < keys.size(); ++i) {
            QTimer::singleShot(800 + i * 300, &app, [&engine, key = QKeySequence(keys[i])] {
                for (QObject *shortcut : engine.rootObjects().constFirst()->findChildren<QObject *>()) {
                    if (qstrcmp(shortcut->metaObject()->className(), "QQuickShortcut") == 0
                        && shortcut->property("enabled").toBool()
                        && QKeySequence(shortcut->property("sequence").toString()) == key) {
                        QMetaObject::invokeMethod(shortcut, "activated");
                        break;
                    }
                }
            });
        }
        const int delay = qEnvironmentVariableIsSet("OMARCHY_LOOK_DELAY_MS") ? qEnvironmentVariableIntValue("OMARCHY_LOOK_DELAY_MS") : 1500;
        QTimer::singleShot(800 + keys.size() * 300 + delay, &app, [&engine, shot] {
            if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst()))
                window->grabWindow().save(shot);
            QCoreApplication::quit();
        });
    }

    return app.exec();
}
