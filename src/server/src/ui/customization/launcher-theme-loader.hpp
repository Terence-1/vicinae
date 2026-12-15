#pragma once
#include <QFileSystemWatcher>
#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QVariantList>

class LauncherTheme;
class QQmlApplicationEngine;

class LauncherThemeLoader : public QObject {
  Q_OBJECT

signals:
  void changed();
  void catalogChanged();
  void diagnosticChanged();

public:
  explicit LauncherThemeLoader(QString directory, QObject *parent = nullptr);
  LauncherTheme *theme() const;
  void setEnabled(bool enabled);
  void select(bool enabled, const QString &id);
  QVariantList entries() const;
  QString diagnostic() const { return m_diagnostic; }
  void reload();

private:
  QString selectedDirectory() const;
  void setDiagnostic(QString diagnostic);
  void updateWatches();
  void apply(QQmlApplicationEngine *engine, LauncherTheme *theme);

  const QString m_directory;
  const QString m_parentDirectory;
  QFileSystemWatcher m_watcher;
  QTimer m_reloadTimer;
  QString m_selection = QStringLiteral("local");
  QString m_diagnostic;
  bool m_enabled = false;
  QQmlApplicationEngine *m_engine = nullptr;
  QPointer<LauncherTheme> m_theme;
};
