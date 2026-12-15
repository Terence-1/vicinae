#pragma once
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QQuickItem>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <expected>

class LauncherRegion : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(Role role READ role WRITE setRole REQUIRED FINAL)

public:
  enum Role { Search, Results, Footer, Unassigned };
  Q_ENUM(Role)

  Role role() const { return m_role; }
  void setRole(Role role);

private:
  Role m_role = Unassigned;
};

class LauncherTheme : public QObject {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(int apiVersion MEMBER m_apiVersion REQUIRED)
  Q_PROPERTY(QQmlComponent *layout MEMBER m_layout)
  Q_PROPERTY(QQmlComponent *background MEMBER m_background)
  Q_PROPERTY(QVariantMap style MEMBER m_style)
  Q_PROPERTY(QQuickItem *layoutItem READ layoutItem CONSTANT)
  Q_PROPERTY(QQuickItem *backgroundItem READ backgroundItem CONSTANT)
  Q_PROPERTY(QQuickItem *searchRegion READ searchRegion CONSTANT)
  Q_PROPERTY(QQuickItem *resultsRegion READ resultsRegion CONSTANT)
  Q_PROPERTY(QQuickItem *footerRegion READ footerRegion CONSTANT)
  Q_PROPERTY(QVariantMap styleValues READ styleValues CONSTANT)

public:
  static constexpr int API_VERSION = 2;

  std::expected<void, QString> prepare();
  QQuickItem *layoutItem() const { return m_layoutItem; }
  QQuickItem *backgroundItem() const { return m_backgroundItem; }
  QQuickItem *searchRegion() const { return m_search; }
  QQuickItem *resultsRegion() const { return m_results; }
  QQuickItem *footerRegion() const { return m_footer; }
  QVariantMap styleValues() const { return m_styleValues; }

private:
  std::expected<void, QString> collectRegions(QQuickItem &item);

  int m_apiVersion = 0;
  QPointer<QQmlComponent> m_layout;
  QPointer<QQmlComponent> m_background;
  QPointer<QQuickItem> m_layoutItem;
  QPointer<QQuickItem> m_backgroundItem;
  QPointer<QQuickItem> m_search;
  QPointer<QQuickItem> m_results;
  QPointer<QQuickItem> m_footer;
  QVariantMap m_style;
  QVariantMap m_styleValues;
};
