#include "askpasscontroller.h"

#include <sodium.h>

#include <QCoreApplication>

#include <cerrno>
#include <unistd.h>

AskpassController::AskpassController(QString prompt, QObject* parent)
    : QObject(parent), m_prompt(std::move(prompt)) {}

QString AskpassController::prompt() const { return m_prompt; }

void AskpassController::accept(QString passphrase) {
  QByteArray output = passphrase.toUtf8();
  sodium_memzero(passphrase.data(),
                 static_cast<size_t>(passphrase.size()) * sizeof(QChar));
  output.append('\n');

  qsizetype written = 0;
  while (written < output.size()) {
    const auto count = ::write(STDOUT_FILENO, output.constData() + written,
                               static_cast<size_t>(output.size() - written));
    if (count > 0) {
      written += count;
    } else if (count < 0 && errno == EINTR) {
      continue;
    } else {
      sodium_memzero(output.data(), static_cast<size_t>(output.size()));
      QCoreApplication::exit(1);
      return;
    }
  }
  sodium_memzero(output.data(), static_cast<size_t>(output.size()));
  QCoreApplication::exit(0);
}

void AskpassController::cancel() { QCoreApplication::exit(1); }
