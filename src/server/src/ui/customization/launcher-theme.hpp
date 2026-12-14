#pragma once
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QQuickItem>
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
  Q_PROPERTY(QQmlComponent *layout MEMBER m_layout REQUIRED)
  Q_PROPERTY(QQuickItem *layoutItem READ layoutItem CONSTANT)
  Q_PROPERTY(QQuickItem *searchRegion READ searchRegion CONSTANT)
  Q_PROPERTY(QQuickItem *resultsRegion READ resultsRegion CONSTANT)
  Q_PROPERTY(QQuickItem *footerRegion READ footerRegion CONSTANT)

public:
  static constexpr int API_VERSION = 2;

  std::expected<void, QString> prepare();
  QQuickItem *layoutItem() const { return m_layoutItem; }
  QQuickItem *searchRegion() const { return m_search; }
  QQuickItem *resultsRegion() const { return m_results; }
  QQuickItem *footerRegion() const { return m_footer; }

private:
  std::expected<void, QString> collectRegions(QQuickItem &item);

  int m_apiVersion = 0;
  QPointer<QQmlComponent> m_layout;
  QPointer<QQuickItem> m_layoutItem;
  QPointer<QQuickItem> m_search;
  QPointer<QQuickItem> m_results;
  QPointer<QQuickItem> m_footer;
};
