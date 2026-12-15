#include <QColor>
#include <array>
#include <utility>

#include "launcher-theme.hpp"
#include "launcher-theme-style.hpp"
#include "launcher-visual.hpp"

namespace {
std::expected<QQuickItem *, QString> createItem(QQmlComponent &component, QObject &owner, QStringView name) {
  if (!component.isReady()) return std::unexpected(QStringLiteral("Expected a %1 component").arg(name));
  auto *object = component.create(component.creationContext());
  if (!object) return std::unexpected(component.errorString());
  object->setParent(&owner);
  auto *item = qobject_cast<QQuickItem *>(object);
  if (!item) return std::unexpected(QStringLiteral("The %1 must create a QtQuick item").arg(name));
  return item;
}
} // namespace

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
  auto style = validateLauncherStyle(m_style);
  if (!style) return std::unexpected(style.error());
  m_styleValues = std::move(*style);
  if (auto visuals = prepareVisuals(); !visuals) return visuals;
  if (m_background) {
    auto background = createItem(*m_background, *this, u"background");
    if (!background) return std::unexpected(background.error());
    m_backgroundItem = *background;
  }
  if (!m_layout) return {};

  auto layout = createItem(*m_layout, *this, u"layout");
  if (!layout) return std::unexpected(layout.error());
  m_layoutItem = *layout;
  if (auto collected = collectRegions(*m_layoutItem); !collected) return collected;
  if (!m_search || !m_results)
    return std::unexpected(QStringLiteral("The layout must have one Search region and one Results region"));
  const auto searchHeight =
      m_styleValues.value(QStringLiteral("search")).toMap().value(QStringLiteral("height"));
  const auto footerHeight =
      m_styleValues.value(QStringLiteral("footer")).toMap().value(QStringLiteral("height"));
  if (searchHeight.isValid()) m_search->setImplicitHeight(searchHeight.toInt());
  if (footerHeight.isValid() && m_footer) m_footer->setImplicitHeight(footerHeight.toInt());
  return {};
}

std::expected<void, QString> LauncherTheme::prepareVisuals() {
  QVariantMap sample{
      {QStringLiteral("title"), QStringLiteral("Vicinae")},
      {QStringLiteral("description"), QString{}},
      {QStringLiteral("subtitle"), QString{}},
      {QStringLiteral("alias"), QString{}},
      {QStringLiteral("shortcutTokens"), QVariantList{}},
      {QStringLiteral("accessories"), QVariantList{}},
      {QStringLiteral("hasIcon"), false},
      {QStringLiteral("selected"), false},
      {QStringLiteral("hovered"), false},
      {QStringLiteral("active"), false},
      {QStringLiteral("invalid"), false},
      {QStringLiteral("stacked"), false},
      {QStringLiteral("hasContent"), true},
      {QStringLiteral("metadataCount"), 0},
      {QStringLiteral("kind"), QString{}},
      {QStringLiteral("foreground"), QColor(Qt::white)},
      {QStringLiteral("muted"), QColor(Qt::lightGray)},
      {QStringLiteral("fontFamily"), QString{}},
      {QStringLiteral("fontSize"), 11.0},
  };
  const auto entries = std::to_array<std::pair<QStringView, QQmlComponent *>>({
      {u"resultContent", m_resultContent},
      {u"sectionContent", m_sectionContent},
      {u"emptyContent", m_emptyContent},
      {u"loadingContent", m_loadingContent},
      {u"gridOverlay", m_gridOverlay},
      {u"formLabel", m_formLabel},
      {u"detailBackground", m_detailBackground},
      {u"previewBackground", m_previewBackground},
  });
  for (const auto &[name, component] : entries) {
    if (!component) continue;
    QQuickItem parent;
    parent.setSize(QSizeF(500, 40));
    if (!LauncherVisual::create(*component, parent, sample))
      return std::unexpected(QStringLiteral("%1 must create a LauncherVisual").arg(name));
    m_visuals.insert(name.toString(), QVariant::fromValue(component));
  }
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
