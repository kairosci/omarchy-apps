#include "askpasscontroller.h"
#include "theme.h"
#include "translator.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QUrl>

#include <sodium.h>

int main(int argc, char* argv[]) {
  if (sodium_init() < 0) return 1;

  qputenv("QT_QPA_PLATFORMTHEME", "generic");
  QGuiApplication app(argc, argv);
  app.setApplicationName(QStringLiteral("omarchy-ssh-askpass"));
  app.setApplicationVersion(QStringLiteral("0.1.0"));
  app.setDesktopFileName(QStringLiteral("omarchy-ssh-askpass"));
  QQuickStyle::setStyle(QStringLiteral("Material"));

  QStringList arguments = app.arguments();
  arguments.removeFirst();
  const QString prompt = arguments.isEmpty()
      ? QStringLiteral("Enter the passphrase for your SSH key")
      : arguments.join(QLatin1Char(' '));
  AskpassController controller(prompt);

  Translator translator;
  app.installTranslator(&translator);
  Theme theme;

  QQmlApplicationEngine engine;
  QObject::connect(&translator, &Translator::changed, &engine,
                   &QQmlEngine::retranslate);
  engine.rootContext()->setContextProperty(QStringLiteral("translator"), &translator);
  engine.rootContext()->setContextProperty(QStringLiteral("theme"), &theme);
  engine.rootContext()->setContextProperty(QStringLiteral("askpass"), &controller);
  engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
  if (engine.rootObjects().isEmpty()) return 1;
  return app.exec();
}
