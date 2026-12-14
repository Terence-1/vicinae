#pragma once
#include <QFileSystemWatcher>
#include <QObject>
#include <QPointer>
#include <QTimer>

class LauncherTheme;
class QQmlApplicationEngine;

class LauncherThemeLoader : public QObject {
  Q_OBJECT

signals:
  void changed();

public:
  explicit LauncherThemeLoader(QString directory, QObject *parent = nullptr);
  LauncherTheme *theme() const;
  void setEnabled(bool enabled);

private:
  void updateWatches();
  void reload();
  void apply(QQmlApplicationEngine *engine, LauncherTheme *theme);

  const QString m_directory;
  const QString m_parentDirectory;
  QFileSystemWatcher m_watcher;
  QTimer m_reloadTimer;
  bool m_enabled = false;
  QQmlApplicationEngine *m_engine = nullptr;
  QPointer<LauncherTheme> m_theme;
};
