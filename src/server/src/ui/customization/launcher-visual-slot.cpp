#include <QJSValue>
#include <utility>

#include "launcher-visual-slot.hpp"
#include "launcher-visual.hpp"

namespace {
QVariant plainValue(const QVariant &value) {
  if (value.metaType() == QMetaType::fromType<QJSValue>()) {
    const auto converted = value.value<QJSValue>().toVariant(QJSValue::ConvertJSObjects);
    return converted.metaType() == QMetaType::fromType<QJSValue>() ? QVariant() : plainValue(converted);
  }
  if (value.typeId() == QMetaType::QVariantMap) {
    auto map = value.toMap();
    for (auto &entry : map)
      entry = plainValue(entry);
    return map;
  }
  if (value.typeId() == QMetaType::QVariantList) {
    auto list = value.toList();
    for (auto &entry : list)
      entry = plainValue(entry);
    return list;
  }
  return value;
}
} // namespace

QQuickItem *LauncherVisualSlot::iconSlot() const { return m_content ? m_content->iconSlot() : nullptr; }

void LauncherVisualSlot::setComponent(QQmlComponent *component) {
  if (m_component == component) return;
  m_component = component;
  emit componentChanged();
  if (isComponentComplete()) updateContent();
}

void LauncherVisualSlot::setPresentation(QVariantMap presentation) {
  for (auto &entry : presentation)
    entry = plainValue(entry);
  if (m_presentation == presentation) return;
  m_presentation = std::move(presentation);
  if (m_content) m_content->setPresentation(m_presentation);
  emit presentationChanged();
}

void LauncherVisualSlot::componentComplete() {
  QQuickItem::componentComplete();
  updateContent();
}

void LauncherVisualSlot::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) {
  QQuickItem::geometryChange(newGeometry, oldGeometry);
  if (m_content) m_content->setSize(newGeometry.size());
}

void LauncherVisualSlot::updateContent() {
  if (m_content) {
    disconnect(m_content, &QObject::destroyed, this, &LauncherVisualSlot::loadedChanged);
    m_content->setParentItem(nullptr);
    m_content->deleteLater();
  }
  m_content = m_component ? LauncherVisual::create(*m_component, *this, m_presentation) : nullptr;
  if (m_content) connect(m_content, &QObject::destroyed, this, &LauncherVisualSlot::loadedChanged);
  emit loadedChanged();
}
