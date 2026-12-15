#include <QDir>
#include <QDirListing>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QQmlApplicationEngine>
#include <QSet>
#include <QtQml/qqmlextensionplugin.h>
#include <utility>

#include "launcher-theme-loader.hpp"
#include "launcher-theme.hpp"

Q_IMPORT_QML_PLUGIN(VicinaeUiPlugin)

Q_LOGGING_CATEGORY(lcLauncherTheme, "vicinae.ui.theme")

namespace {
constexpr auto BUILTIN_THEMES = ":/vicinae/launcher-themes";

QUrl themeUrl(const QString &path) {
  return path.startsWith(u':') ? QUrl(QStringLiteral("qrc") + path) : QUrl::fromLocalFile(path);
}

QVariantMap themeEntry(const QString &id, const QString &name, const QString &description,
                       const QUrl &preview) {
  return {{QStringLiteral("id"), id},
          {QStringLiteral("displayName"), name},
          {QStringLiteral("description"), description},
          {QStringLiteral("preview"), preview}};
}

void appendThemes(QVariantList &themes, const QDir &root, const QString &prefix) {
  const auto directories = root.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
  for (const auto &entry : directories) {
    if (prefix == u"builtin:" && entry.fileName() == u"default") continue;
    const QDir directory(entry.filePath());
    if (!directory.exists(QStringLiteral("launcher.qml"))) continue;
    QFile file(directory.filePath(QStringLiteral("metadata.json")));
    const auto metadata = file.open(QIODevice::ReadOnly) && file.size() <= 64 * 1024
                              ? QJsonDocument::fromJson(file.readAll()).object()
                              : QJsonObject();
    const auto filename = metadata.value(QStringLiteral("preview")).toString();
    const auto preview =
        !filename.isEmpty() && filename == QFileInfo(filename).fileName() && directory.exists(filename)
            ? themeUrl(directory.filePath(filename))
            : QUrl();
    themes.append(themeEntry(prefix + entry.fileName(),
                             metadata.value(QStringLiteral("name")).toString(entry.fileName()),
                             metadata.value(QStringLiteral("description")).toString(), preview));
  }
}
} // namespace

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

QVariantList LauncherThemeLoader::entries() const {
  QVariantList result;
  result.append(themeEntry(QStringLiteral("default"), tr("Default Vicinae"),
                           tr("Use Vicinae’s built-in layout."),
                           themeUrl(QStringLiteral(":/vicinae/launcher-themes/default/preview.svg"))));
  result.append(themeEntry(QStringLiteral("local"), tr("Local QML file"), tr("Load ui/launcher.qml."), {}));
  appendThemes(result, QDir(QString::fromLatin1(BUILTIN_THEMES)), QStringLiteral("builtin:"));
  appendThemes(result, QDir(QDir(m_directory).filePath(QStringLiteral("themes"))), QStringLiteral("user:"));
  return result;
}

QString LauncherThemeLoader::selectedDirectory() const {
  if (m_selection == u"local") return m_directory;
  const auto prefix = m_selection.section(u':', 0, 0);
  const auto name = m_selection.section(u':', 1);
  if (name.isEmpty() || name == u"." || name == u".." || name != QFileInfo(name).fileName()) return {};
  if (prefix == u"builtin") return QDir(QString::fromLatin1(BUILTIN_THEMES)).filePath(name);
  if (prefix == u"user") return QDir(m_directory).filePath(QStringLiteral("themes/") + name);
  return {};
}

void LauncherThemeLoader::setEnabled(bool enabled) { select(enabled, m_selection); }

void LauncherThemeLoader::select(bool enabled, const QString &id) {
  if (m_enabled == enabled && m_selection == id) return;
  m_selection = id;
  m_enabled = enabled;
  m_reloadTimer.stop();
  reload();
}

void LauncherThemeLoader::setDiagnostic(QString diagnostic) {
  if (diagnostic == m_diagnostic) return;
  m_diagnostic = std::move(diagnostic);
  emit diagnosticChanged();
}

void LauncherThemeLoader::updateWatches() {
  QSet<QString> paths;
  if (QFileInfo(m_parentDirectory).isDir()) paths.insert(m_parentDirectory);
  const QDir ui(m_directory);
  if (ui.exists()) paths.insert(m_directory);
  const QDir themes(ui.filePath(QStringLiteral("themes")));
  if (themes.exists()) paths.insert(themes.path());

  const auto directory = selectedDirectory();
  if (m_enabled && !directory.isEmpty() && !directory.startsWith(u':') && QDir(directory).exists()) {
    paths.insert(directory);
    for (const auto &entry : QDirListing(directory, QDirListing::IteratorFlag::Recursive)) {
      if (m_selection == u"local" && entry.filePath().startsWith(themes.path() + u'/')) continue;
      if (entry.isDir() || entry.suffix() == u"qml" || entry.suffix() == u"js" || entry.suffix() == u"mjs" ||
          entry.fileName() == u"qmldir" || entry.fileName() == u"metadata.json")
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
  updateWatches();
  emit catalogChanged();
  if (!m_enabled || m_selection == u"default") {
    setDiagnostic({});
    apply(nullptr, nullptr);
    return;
  }

  const auto directory = selectedDirectory();
  const auto path =
      directory.isEmpty() ? QString() : QDir(directory).filePath(QStringLiteral("launcher.qml"));
  if (path.isEmpty() || !QFileInfo::exists(path)) {
    setDiagnostic(m_selection == u"local" ? QString()
                                          : tr("Launcher theme “%1” could not be found.").arg(m_selection));
    apply(nullptr, nullptr);
    return;
  }

  auto *engine = new QQmlApplicationEngine(this);
  QString warning;
  const auto connection = connect(engine, &QQmlEngine::warnings, engine, [&warning](const auto &warnings) {
    if (warning.isEmpty() && !warnings.isEmpty()) warning = warnings.first().toString();
  });
  engine->load(themeUrl(path));
  auto *theme = engine->rootObjects().isEmpty()
                    ? nullptr
                    : qobject_cast<LauncherTheme *>(engine->rootObjects().first());
  auto prepared = theme ? theme->prepare()
                        : std::unexpected(QStringLiteral("Expected a LauncherTheme root with apiVersion: 2"));
  disconnect(connection);

  if (!prepared || !warning.isEmpty()) {
    const auto error = warning.isEmpty() ? QStringLiteral("%1: %2").arg(path, prepared.error()) : warning;
    setDiagnostic(error);
    qCWarning(lcLauncherTheme).noquote() << "Theme was not applied:" << error;
    engine->deleteLater();
    return;
  }
  setDiagnostic({});
  apply(engine, theme);
  qCInfo(lcLauncherTheme) << "Loaded launcher theme from" << path;
}

void LauncherThemeLoader::apply(QQmlApplicationEngine *engine, LauncherTheme *theme) {
  auto *previous = std::exchange(m_engine, engine);
  m_theme = theme;
  if (previous || engine) emit changed();
  if (previous) previous->deleteLater();
}
