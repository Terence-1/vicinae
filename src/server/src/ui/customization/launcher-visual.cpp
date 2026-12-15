#include <utility>

#include "launcher-visual.hpp"

namespace {
ResultIcon *findIcon(QQuickItem &item) {
  if (auto *icon = qobject_cast<ResultIcon *>(&item)) return icon;
  for (auto *child : item.childItems()) {
    if (auto *icon = findIcon(*child)) return icon;
  }
  return nullptr;
}
} // namespace

ResultIcon::ResultIcon(QQuickItem *parent) : QQuickItem(parent) { setImplicitSize(26, 26); }

QQuickItem *LauncherVisual::iconSlot() const {
  for (auto *item : childItems()) {
    if (auto *icon = findIcon(*item)) return icon;
  }
  return nullptr;
}

void LauncherVisual::setPresentation(QVariantMap presentation) {
  if (m_presentation == presentation) return;
  m_presentation = std::move(presentation);
  emit presentationChanged();
}

LauncherVisual *LauncherVisual::create(QQmlComponent &component, QQuickItem &parent,
                                       const QVariantMap &state) {
  if (!component.isReady()) return nullptr;
  auto *object = component.beginCreate(component.creationContext());
  if (!object) return nullptr;
  auto *visual = qobject_cast<LauncherVisual *>(object);
  if (visual) {
    visual->setParent(&parent);
    visual->setParentItem(&parent);
    visual->setSize(parent.size());
    visual->setPresentation(state);
  }
  component.completeCreate();
  if (visual && !component.isError()) return visual;
  if (visual) visual->setParentItem(nullptr);
  object->deleteLater();
  return nullptr;
}
