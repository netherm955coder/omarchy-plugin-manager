#pragma once
#include <QObject>
#include <QProcess>
#include <QVariantList>
class Backend : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantList plugins READ plugins NOTIFY changed)
  Q_PROPERTY(QString status READ status NOTIFY changed)
  Q_PROPERTY(bool busy READ busy NOTIFY changed)
public:
  explicit Backend(QObject *parent = nullptr);
  ~Backend() override;
  QVariantList plugins() const { return m_plugins; }
  QString status() const { return m_status; }
  bool busy() const { return m_busy; }
  Q_INVOKABLE void refresh();
  Q_INVOKABLE void operate(const QString &action, const QString &value);
signals:
  void changed();

private:
  void run(const QStringList &args, bool readList = false);
  QVariantList m_plugins;
  QString m_status;
  bool m_busy = false;
  QProcess *m_process = nullptr;
};
