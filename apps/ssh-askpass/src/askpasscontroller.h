#pragma once

#include <QObject>
#include <QString>

class AskpassController final : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString prompt READ prompt CONSTANT)

 public:
  explicit AskpassController(QString prompt, QObject* parent = nullptr);

  [[nodiscard]] QString prompt() const;

  Q_INVOKABLE void accept(QString passphrase);
  Q_INVOKABLE void cancel();

 private:
  QString m_prompt;
};
