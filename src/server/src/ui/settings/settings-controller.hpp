#pragma once
#include <QObject>
#include "common/entrypoint.hpp"
#include "common/context.hpp"

class SettingsWindow;
class LauncherThemeLoader;

class SettingsController : public QObject {
  Q_OBJECT

public:
  SettingsController(ApplicationContext &ctx, LauncherThemeLoader &themes);
  ~SettingsController();

  void openWindow();
  bool closeWindow(bool destroy = true);
  void openExtensionPreferences(const EntrypointId &id);
  void openToolPreferences(const EntrypointId &id);
  void openTab(const QString &tabId);
  void openSubpage(const QString &providerId, const QString &subpage);

private:
  void createSettingsWindow();
  void destroySettingsWindow();

  ApplicationContext &m_ctx;
  LauncherThemeLoader &m_themes;
  SettingsWindow *m_window = nullptr;
  bool m_isClosing = false;
};
