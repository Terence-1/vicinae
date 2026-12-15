#include "launcher-theme.hpp"

void LauncherRegion::setRole(Role role) {
  if (isComponentComplete()) return;
  m_role = role;
  switch (role) {
  case Search:
    setImplicitHeight(60);
    break;
  case Footer:
    setImplicitHeight(41);
    break;
  default:
    setImplicitHeight(0);
    break;
  }
}

std::expected<void, QString> LauncherTheme::prepare() {
  if (m_apiVersion != API_VERSION)
    return std::unexpected(QStringLiteral("Unsupported launcher theme API version: %1").arg(m_apiVersion));
  if (!m_layout || !m_layout->isReady())
    return std::unexpected(QStringLiteral("Expected a layout component"));

  auto *object = m_layout->create(m_layout->creationContext());
  if (!object) return std::unexpected(m_layout->errorString());
  object->setParent(this);
  m_layoutItem = qobject_cast<QQuickItem *>(object);
  if (!m_layoutItem) return std::unexpected(QStringLiteral("The layout must create a QtQuick item"));
  if (auto collected = collectRegions(*m_layoutItem); !collected) return collected;
  if (!m_search || !m_results)
    return std::unexpected(QStringLiteral("The layout must have one Search region and one Results region"));
  return {};
}

std::expected<void, QString> LauncherTheme::collectRegions(QQuickItem &item) {
  if (auto *region = qobject_cast<LauncherRegion *>(&item)) {
    QPointer<QQuickItem> *target = nullptr;
    QStringView name;
    switch (region->role()) {
    case LauncherRegion::Search:
      target = &m_search;
      name = u"Search";
      break;
    case LauncherRegion::Results:
      target = &m_results;
      name = u"Results";
      break;
    case LauncherRegion::Footer:
      target = &m_footer;
      name = u"Footer";
      break;
    default:
      return std::unexpected(QStringLiteral("Unknown launcher region role"));
    }
    if (*target) return std::unexpected(QStringLiteral("Duplicate %1 region").arg(name));
    *target = region;
  }
  for (auto *child : item.childItems()) {
    if (auto collected = collectRegions(*child); !collected) return collected;
  }
  return {};
}
