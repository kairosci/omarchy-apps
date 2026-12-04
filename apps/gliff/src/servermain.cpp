#include "captureworker.h"
#include "clientinput.h"
#include "framedconnection.h"
#include "hypripc.h"
#include "serverhandshake.h"
#include "serversession.h"
#include "stdioiodevice.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDateTime>
#include <QThread>
#include <QUuid>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <unistd.h>

namespace {

using namespace gliff;

class StdioServer final : public QObject {
  Q_OBJECT

 public:
  explicit StdioServer(bool lowBandwidth, bool fullChroma,
                       bool headlessOutput, QString requestedOutput,
                       QObject* parent = nullptr)
      : QObject(parent),
        m_lowBandwidth(lowBandwidth),
        m_fullChroma(fullChroma),
        m_headlessOutput(headlessOutput),
        m_requestedOutput(std::move(requestedOutput)),
        m_connection(&m_device, MessageDirection::Client, MessageDirection::Server),
        m_handshake(&m_connection) {
    connect(&m_captureThread, &QThread::finished, this, [this] {
      m_worker = nullptr;
      if (m_pendingResize) {
        const auto [width, height, scale] = *m_pendingResize;
        m_pendingResize.reset();
        try {
          const auto monitor = m_output->resize(width, height, scale);
          m_input->setExtent(logicalDimension(monitor.width, monitor.scale),
                              logicalDimension(monitor.height, monitor.scale));
          sendStreamConfig(monitor.width, monitor.height,
                           static_cast<quint32>(scale * 1000));
          startCapture(monitor.width, monitor.height);
          return;
        } catch (const std::exception& error) {
          std::fprintf(stderr, "gliff-server: resize failed: %s\n", error.what());
        }
      }
      QCoreApplication::quit();
    });
    connect(&m_handshake, &ServerHandshake::helloReceived, this,
            &StdioServer::prepareSession);
    connect(&m_handshake, &ServerHandshake::failed, this,
            [this](const QString& message) {
              std::fprintf(stderr, "gliff-server: %s\n", qPrintable(message));
              stopCapture();
              if (!m_captureThread.isRunning()) QCoreApplication::quit();
            });
    connect(&m_device, &StdioDevice::inputClosed, this, [this] {
      stopCapture();
      if (!m_captureThread.isRunning()) QCoreApplication::quit();
    });
    connect(&m_device, &StdioDevice::failed, this,
            [this](const QString& message) {
              std::fprintf(stderr, "gliff-server: %s\n", qPrintable(message));
              stopCapture();
              if (!m_captureThread.isRunning()) QCoreApplication::quit();
            });
  }

  ~StdioServer() override {
    stopCapture();
    m_captureThread.wait();
  }

 private slots:
  void prepareSession() {
    try {
      const auto& hello = *m_handshake.clientHello();
      if (!hello.caps.codecs.contains(Codec::H264)) {
        m_handshake.reportSetupFailure(QStringLiteral("client does not support H.264"));
        return;
      }
      ChromaMode chroma;
      if (m_lowBandwidth && hello.caps.chroma.contains(ChromaMode::Single420)) {
        chroma = ChromaMode::Single420;
      } else if (m_lowBandwidth) {
        m_handshake.reportSetupFailure(
            QStringLiteral("low-bandwidth mode requires client 4:2:0 support"));
        return;
      } else if (m_fullChroma && hello.caps.chroma.contains(ChromaMode::Dual420)) {
        chroma = ChromaMode::Dual420;
      } else if (m_fullChroma) {
        m_handshake.reportSetupFailure(
            QStringLiteral("full-chroma mode requires client dual 4:2:0 support"));
        return;
      } else if (hello.caps.chroma.contains(ChromaMode::Dual420)) {
        chroma = ChromaMode::Dual420;
      } else if (hello.caps.chroma.contains(ChromaMode::Single420)) {
        chroma = ChromaMode::Single420;
      } else {
        m_handshake.reportSetupFailure(QStringLiteral("client has no supported H.264 chroma mode"));
        return;
      }

      const quint32 width = evenDimension(std::clamp(hello.caps.maxWidth, 320U, 1920U));
      const quint32 height = evenDimension(std::clamp(hello.caps.maxHeight, 240U, 1080U));
      m_instance = HyprInstance::discover();
      HyprMonitor monitor;
      if (m_headlessOutput) {
        const QString outputName = QStringLiteral("gliff-%1-%2")
                                       .arg(QCoreApplication::applicationPid())
                                       .arg(QUuid::createUuid().toString(QUuid::Id128).first(8));
        m_output = std::make_unique<HeadlessOutput>(*m_instance, outputName,
                                                    width, height);
        monitor = m_output->monitor();
      } else {
        const auto monitors = m_instance->monitors();
        auto selected = monitors.cend();
        for (auto it = monitors.cbegin(); it != monitors.cend(); ++it) {
          if (it->disabled || it->width == 0 || it->height == 0) continue;
          if (!m_requestedOutput.isEmpty() && it->name == m_requestedOutput) {
            selected = it;
            break;
          }
          if (m_requestedOutput.isEmpty() && it->focused) selected = it;
        }
        if (selected == monitors.cend()) {
          throw std::runtime_error(
              m_requestedOutput.isEmpty()
                  ? "Hyprland has no focused enabled monitor"
                  : "requested Hyprland monitor does not exist or is disabled");
        }
        monitor = *selected;
      }
      const QString outputName = monitor.name;
      m_input = std::make_unique<ClientInput>(
          outputName, hello.keymap, logicalDimension(monitor.width, monitor.scale),
          logicalDimension(monitor.height, monitor.scale));
      m_session = std::make_unique<ServerSession>(
          &m_handshake, &m_connection, *m_input, hello.caps, m_headlessOutput);
      connect(m_session.get(), &ServerSession::finished, this,
              [this] { stopCapture(); });
      connect(m_session.get(), &ServerSession::failed, this,
              [this](const QString& message) {
                std::fprintf(stderr, "gliff-server: %s\n", qPrintable(message));
                stopCapture();
              });
      connect(m_session.get(), &ServerSession::resizeRequested, this,
              [this](quint32 width, quint32 height, double scale) {
                if (!m_headlessOutput || !m_output) return;
                m_pendingResize = std::tuple{width, height,
                                             static_cast<float>(scale)};
                stopCapture();
              });
      connect(m_session.get(), &ServerSession::keyframeRequested, this,
              [this] {
                if (m_worker) m_worker->requestKeyframe();
              });

      const auto scaleMilli = static_cast<quint32>(monitor.scale * 1000.0F);
      const OutputInfo output{outputName, monitor.width, monitor.height, scaleMilli};
      if (!m_handshake.acknowledge(
              SessionInfo{m_headlessOutput, outputName}, {output})) return;

      m_outputName = outputName;
      m_chroma = chroma;
      sendStreamConfig(monitor.width, monitor.height, scaleMilli);
      startCapture(monitor.width, monitor.height);
    } catch (const std::exception& error) {
      m_handshake.reportSetupFailure(QString::fromUtf8(error.what()));
    }
  }

 private:
  static quint32 evenDimension(quint32 value) { return value & ~quint32{1}; }

  static quint32 logicalDimension(quint32 physical, float scale) {
    if (!std::isfinite(scale) || scale <= 0.0F) {
      throw std::runtime_error("Hyprland returned an invalid output scale");
    }
    return std::max(1U, static_cast<quint32>(std::lround(physical / scale)));
  }

  void sendStreamConfig(quint32 width, quint32 height, quint32 scaleMilli) {
    StreamConfig config;
    config.codec = Codec::H264;
    config.chroma = m_chroma;
    config.pipeline = VideoPipeline::Cpu;
    config.width = width;
    config.height = height;
    config.scaleMilli = scaleMilli;
    config.viewWidth = width;
    config.viewHeight = height;
    config.fpsCap = 30;
    if (!m_connection.sendMessage(makeServerStreamConfigMessage(config))) {
      throw std::runtime_error("could not send Gliff stream configuration");
    }
  }

  void startCapture(quint32 width, quint32 height) {
      auto* worker = new CaptureWorker(
          m_outputName,
          SoftwareEncoderSettings{width, height,
                                  m_lowBandwidth ? 2'000'000U : 8'000'000U,
                                  30},
          m_chroma);
      worker->moveToThread(&m_captureThread);
      connect(&m_captureThread, &QThread::started, worker, &CaptureWorker::run);
      connect(worker, &CaptureWorker::frameEncoded, this,
              [this](quint64 frameId, quint64 pts, EncodedVideoFrame frame) {
                if (m_session && !m_session->sendVideoFrame(frameId, pts, frame)) {
                  stopCapture();
                }
              }, Qt::BlockingQueuedConnection);
      connect(worker, &CaptureWorker::failed, this, [this](const QString& message) {
        std::fprintf(stderr, "gliff-server: %s\n", qPrintable(message));
        stopCapture();
      }, Qt::QueuedConnection);
      connect(worker, &CaptureWorker::finished, &m_captureThread,
              &QThread::quit);
      connect(&m_captureThread, &QThread::finished, worker, &QObject::deleteLater);
      m_worker = worker;
      m_captureThread.start();
  }

  void stopCapture() {
    if (m_worker) m_worker->requestStop();
    if (!m_captureThread.isRunning()) QCoreApplication::quit();
  }

  StdioDevice m_device;
  bool m_lowBandwidth = false;
  bool m_fullChroma = false;
  bool m_headlessOutput = false;
  QString m_requestedOutput;
  FramedConnection m_connection;
  ServerHandshake m_handshake;
  std::optional<HyprInstance> m_instance;
  std::unique_ptr<HeadlessOutput> m_output;
  std::unique_ptr<ClientInput> m_input;
  std::unique_ptr<ServerSession> m_session;
  QString m_outputName;
  ChromaMode m_chroma = ChromaMode::Single420;
  std::optional<std::tuple<quint32, quint32, float>> m_pendingResize;
  QThread m_captureThread;
  CaptureWorker* m_worker = nullptr;
};

}  // namespace

int main(int argc, char* argv[]) {
  QCoreApplication app(argc, argv);
  QCoreApplication::setApplicationName(QStringLiteral("gliff-server"));
  QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));

  QCommandLineParser parser;
  parser.setApplicationDescription(QStringLiteral("Headless H.264 server for Gliff"));
  parser.addHelpOption();
  parser.addVersionOption();
  const QCommandLineOption stdioOption(QStringLiteral("stdio"),
                                       QStringLiteral("Use stdin/stdout for the protocol (SSH mode)"));
  const QCommandLineOption lowBandwidthOption(
      QStringLiteral("low-bandwidth"),
      QStringLiteral("Use single-stream 4:2:0 with a reduced video bitrate"));
  const QCommandLineOption fullChromaOption(
      QStringLiteral("full-chroma"),
      QStringLiteral("Require dual-stream 4:2:0 for full-resolution color"));
  const QCommandLineOption headlessOption(
      QStringLiteral("headless"),
      QStringLiteral("Create a private output that follows the client's size"));
  const QCommandLineOption outputOption(
      QStringLiteral("output"),
      QStringLiteral("Mirror this Hyprland output (default: focused output)"),
      QStringLiteral("name"));
  parser.addOption(stdioOption);
  parser.addOption(lowBandwidthOption);
  parser.addOption(fullChromaOption);
  parser.addOption(headlessOption);
  parser.addOption(outputOption);
  parser.process(app);
  if (!parser.isSet(stdioOption)) {
    std::fprintf(stderr, "gliff-server: currently only --stdio mode is supported\n");
    return 2;
  }
  if (isatty(STDOUT_FILENO)) {
    std::fprintf(stderr, "gliff-server: protocol stdout must not be a terminal\n");
    return 2;
  }

  try {
    if (parser.isSet(lowBandwidthOption) && parser.isSet(fullChromaOption)) {
      std::fprintf(stderr,
                   "gliff-server: --low-bandwidth and --full-chroma are mutually exclusive\n");
      return 2;
    }
    if (parser.isSet(headlessOption) && parser.isSet(outputOption)) {
      std::fprintf(stderr,
                   "gliff-server: --headless and --output are mutually exclusive\n");
      return 2;
    }
    StdioServer server(parser.isSet(lowBandwidthOption),
                       parser.isSet(fullChromaOption),
                       parser.isSet(headlessOption), parser.value(outputOption));
    return app.exec();
  } catch (const std::exception& error) {
    std::fprintf(stderr, "gliff-server: %s\n", error.what());
    return 1;
  }
}

#include "servermain.moc"
