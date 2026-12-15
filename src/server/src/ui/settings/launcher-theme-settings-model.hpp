#pragma once
#include <QObject>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include "ui/quick/completion-model.hpp"

namespace config {
class Manager;
}
class LauncherThemeLoader;

class LauncherThemeSettingsModel : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(CompletionModel *options READ options CONSTANT)
  Q_PROPERTY(QVariantMap current READ current NOTIFY changed)
  Q_PROPERTY(QString diagnostic READ diagnostic NOTIFY changed)
  Q_PROPERTY(bool safeMode READ safeMode CONSTANT)

public:
  Q_INVOKABLE void select(const QString &id);
  Q_INVOKABLE void reload();

signals:
  void changed();

public:
  LauncherThemeSettingsModel(config::Manager &config, LauncherThemeLoader &themes, QObject *parent);

  CompletionModel *options() { return &m_options; }
  QVariantMap current() const;
  QString diagnostic() const;
  bool safeMode() const;

private:
  config::Manager &m_config;
  LauncherThemeLoader &m_themes;
  CompletionModel m_options;
  QVariantList m_entries;
};
