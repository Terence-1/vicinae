#pragma once
#include <QQmlComponent>
#include <QQuickItem>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

class ResultIcon : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT

public:
  explicit ResultIcon(QQuickItem *parent = nullptr);
};

class LauncherVisual : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QVariantMap presentation READ presentation NOTIFY presentationChanged)

signals:
  void presentationChanged();

public:
  QVariantMap presentation() const { return m_presentation; }
  void setPresentation(QVariantMap presentation);
  QQuickItem *iconSlot() const;
  static LauncherVisual *create(QQmlComponent &component, QQuickItem &parent, const QVariantMap &state);

private:
  QVariantMap m_presentation;
};
