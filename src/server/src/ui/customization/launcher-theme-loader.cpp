#include <QDir>
#include <QDirListing>
#include <QFileInfo>
#include <QLoggingCategory>
#include <QQmlApplicationEngine>
#include <QSet>
#include <QtQml/qqmlextensionplugin.h>
#include <utility>

#include "launcher-theme-loader.hpp"
#include "launcher-theme.hpp"

Q_IMPORT_QML_PLUGIN(VicinaeUiPlugin)

Q_LOGGING_CATEGORY(lcLauncherTheme, "vicinae.ui.theme")

LauncherThemeLoader::LauncherThemeLoader(QString directory, QObject *parent)
    : QObject(parent), m_directory(std::move(directory)),
      m_parentDirectory(QFileInfo(m_directory).absolutePath()) {
  m_reloadTimer.setSingleShot(true);
  m_reloadTimer.setInterval(150);
  connect(&m_reloadTimer, &QTimer::timeout, this, &LauncherThemeLoader::reload);
  connect(&m_watcher, &QFileSystemWatcher::fileChanged, &m_reloadTimer, qOverload<>(&QTimer::start));
  connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this](const QString &path) {
    if (path == m_parentDirectory &&
        QFileInfo(m_directory).isDir() == m_watcher.directories().contains(m_directory))
      return;
    m_reloadTimer.start();
  });
}

LauncherTheme *LauncherThemeLoader::theme() const { return m_theme; }

void LauncherThemeLoader::setEnabled(bool enabled) {
  if (m_enabled == enabled) return;
  m_enabled = enabled;
  if (enabled) {
    reload();
    return;
  }
  m_reloadTimer.stop();
  const auto paths = m_watcher.directories() + m_watcher.files();
  if (!paths.isEmpty()) m_watcher.removePaths(paths);
  apply(nullptr, nullptr);
}

void LauncherThemeLoader::updateWatches() {
  QSet<QString> paths;
  if (QFileInfo(m_parentDirectory).isDir()) paths.insert(m_parentDirectory);
  if (QFileInfo(m_directory).isDir()) {
    paths.insert(m_directory);
    for (const auto &entry : QDirListing(m_directory, QDirListing::IteratorFlag::Recursive)) {
      if (entry.isDir() || entry.suffix() == u"qml" || entry.suffix() == u"js" || entry.suffix() == u"mjs" ||
          entry.fileName() == u"qmldir")
        paths.insert(entry.filePath());
    }
  }

  const auto watched = m_watcher.directories() + m_watcher.files();
  const QSet<QString> current(watched.cbegin(), watched.cend());
  const auto remove = (current - paths).values();
  const auto add = (paths - current).values();
  if (!remove.isEmpty()) m_watcher.removePaths(remove);
  if (!add.isEmpty()) {
    const auto failed = m_watcher.addPaths(add);
    if (!failed.isEmpty()) qCWarning(lcLauncherTheme) << "Could not watch theme paths:" << failed;
  }
}

void LauncherThemeLoader::reload() {
  if (!m_enabled) return;
  updateWatches();
  const auto path = QDir(m_directory).filePath(QStringLiteral("launcher.qml"));
  if (!QFileInfo::exists(path)) {
    apply(nullptr, nullptr);
    return;
  }

  auto *engine = new QQmlApplicationEngine(this);
  QString warning;
  const auto connection = connect(engine, &QQmlEngine::warnings, engine, [&warning](const auto &warnings) {
    if (warning.isEmpty() && !warnings.isEmpty()) warning = warnings.first().toString();
  });
  engine->load(QUrl::fromLocalFile(path));
  auto *theme = engine->rootObjects().isEmpty()
                    ? nullptr
                    : qobject_cast<LauncherTheme *>(engine->rootObjects().first());
  auto prepared = theme ? theme->prepare()
                        : std::unexpected(QStringLiteral("Expected a LauncherTheme root with apiVersion: 2"));
  disconnect(connection);

  if (!prepared || !warning.isEmpty()) {
    qCWarning(lcLauncherTheme).noquote()
        << "Theme was not applied:" << path << (warning.isEmpty() ? prepared.error() : warning);
    engine->deleteLater();
    return;
  }
  apply(engine, theme);
  qCInfo(lcLauncherTheme) << "Loaded launcher theme from" << path;
}

void LauncherThemeLoader::apply(QQmlApplicationEngine *engine, LauncherTheme *theme) {
  auto *previous = std::exchange(m_engine, engine);
  m_theme = theme;
  if (previous || engine) emit changed();
  if (previous) previous->deleteLater();
}
