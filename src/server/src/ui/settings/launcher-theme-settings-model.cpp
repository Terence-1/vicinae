#include "ui/settings/launcher-theme-settings-model.hpp"
#include "config/config.hpp"
#include "launcher-theme-loader.hpp"

LauncherThemeSettingsModel::LauncherThemeSettingsModel(config::Manager &config, LauncherThemeLoader &themes,
                                                       QObject *parent)
    : QObject(parent), m_config(config), m_themes(themes), m_entries(themes.entries()) {
  m_options.setItems(m_entries);
  connect(&m_config, &config::Manager::configChanged, this, &LauncherThemeSettingsModel::changed);
  connect(&m_themes, &LauncherThemeLoader::diagnosticChanged, this, &LauncherThemeSettingsModel::changed);
  connect(&m_themes, &LauncherThemeLoader::catalogChanged, this, [this] {
    auto entries = m_themes.entries();
    if (m_entries == entries) return;
    m_entries = std::move(entries);
    m_options.setItems(m_entries);
    emit changed();
  });
}

QVariantMap LauncherThemeSettingsModel::current() const {
  const auto &window = m_config.value().launcherWindow;
  const auto id =
      safeMode() || !window.customUi ? QStringLiteral("default") : QString::fromStdString(window.customTheme);
  return m_options.itemDataById(id);
}

QString LauncherThemeSettingsModel::diagnostic() const { return m_themes.diagnostic(); }

bool LauncherThemeSettingsModel::safeMode() const {
  return qEnvironmentVariableIsSet("VICINAE_DISABLE_CUSTOM_UI");
}

void LauncherThemeSettingsModel::select(const QString &id) {
  if (safeMode() || m_options.itemDataById(id).isEmpty()) return;
  const bool enabled = id != u"default";
  m_config.mergeWithUser(
      {.launcherWindow = config::Partial<config::WindowConfig>{
           .customUi = enabled, .customTheme = enabled ? id.toStdString() : std::string("local")}});
}

void LauncherThemeSettingsModel::reload() { m_themes.reload(); }
