#pragma once
#include <QPointer>
#include <QQmlComponent>
#include <QQuickItem>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

class LauncherVisual;

class LauncherVisualSlot : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QQmlComponent *component READ component WRITE setComponent NOTIFY componentChanged)
  Q_PROPERTY(QVariantMap presentation READ presentation WRITE setPresentation NOTIFY presentationChanged)
  Q_PROPERTY(bool loaded READ loaded NOTIFY loadedChanged)
  Q_PROPERTY(QQuickItem *iconSlot READ iconSlot NOTIFY loadedChanged)

signals:
  void componentChanged();
  void presentationChanged();
  void loadedChanged();

public:
  QQmlComponent *component() const { return m_component; }
  bool loaded() const { return !m_content.isNull(); }
  QQuickItem *iconSlot() const;
  QVariantMap presentation() const { return m_presentation; }
  void setComponent(QQmlComponent *component);
  void setPresentation(QVariantMap presentation);

protected:
  void componentComplete() override;
  void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

private:
  void updateContent();
  QPointer<QQmlComponent> m_component;
  QPointer<LauncherVisual> m_content;
  QVariantMap m_presentation;
};
