#include "backend.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QUrl>
Backend::Backend(QObject *parent) : QObject(parent) { refresh(); }
Backend::~Backend() {
  if (m_process && m_process->state() != QProcess::NotRunning) {
    m_process->terminate();
    m_process->waitForFinished(1000);
  }
}
void Backend::refresh() {
  if (!m_busy)
    run({"plugin", "list", "--json"}, true);
}
void Backend::operate(const QString &action, const QString &value) {
  if (action == "add") {
    const QUrl url(value);
    if (url.scheme() != "https" || url.host() != "github.com" ||
        url.path().split('/', Qt::SkipEmptyParts).size() != 2 ||
        !url.userInfo().isEmpty() || !url.query().isEmpty() ||
        !url.fragment().isEmpty()) {
      m_status = tr("Enter a GitHub HTTPS repository URL.");
      emit changed();
      return;
    }
    if (!m_busy)
      run({"plugin", "add", value, "--yes"});
    return;
  }
  if (!QRegularExpression("^[A-Za-z0-9][A-Za-z0-9._-]*$")
           .match(value)
           .hasMatch()) {
    m_status = tr("Invalid plugin ID.");
    emit changed();
    return;
  }
  if (m_busy)
    return;
  if (action == "enable" || action == "disable")
    run({"plugin", action, value});
  else if (action == "update" || action == "remove")
    run({"plugin", action, value, "--yes"});
}
void Backend::run(const QStringList &args, bool readList) {
  m_busy = true;
  m_status = tr("Working…");
  emit changed();
  auto *process = new QProcess(this);
  m_process = process;
  connect(process, &QProcess::finished, this,
          [this, process, readList](int code, QProcess::ExitStatus exit) {
            const QByteArray out = process->readAllStandardOutput();
            const QString err =
                QString::fromUtf8(process->readAllStandardError()).trimmed();
            if (exit == QProcess::NormalExit && code == 0) {
              if (readList) {
                const QJsonDocument doc = QJsonDocument::fromJson(out);
                m_plugins = doc.array().toVariantList();
                m_status = tr("Loaded %1 plugins.").arg(m_plugins.size());
              } else
                m_status = QString::fromUtf8(out).trimmed();
            } else
              m_status =
                  err.isEmpty() ? tr("Operation failed (%1).").arg(code) : err;
            m_busy = false;
            m_process = nullptr;
            emit changed();
            process->deleteLater();
            if (!readList && code == 0)
              refresh();
          });
  process->start("omarchy", args);
}
