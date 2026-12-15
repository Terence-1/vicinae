#include <algorithm>
#include <cmath>

#include "launcher-theme-geometry.hpp"

namespace launcherThemeGeometry {
int dimension(const QVariantMap &geometry, bool horizontal, int fallback, int available, qreal implicitSize) {
  const auto size = geometry.value(horizontal ? QStringLiteral("width") : QStringLiteral("height"));
  const auto min = geometry.value(horizontal ? QStringLiteral("minWidth") : QStringLiteral("minHeight"));
  const auto max = geometry.value(horizontal ? QStringLiteral("maxWidth") : QStringLiteral("maxHeight"));
  if (!size.isValid() && !min.isValid() && !max.isValid()) return fallback;

  qreal preferred = fallback;
  if (size.typeId() == QMetaType::Int) {
    preferred = size.toInt();
  } else if (const auto text = size.toString(); text == u"content") {
    if (std::isfinite(implicitSize) && implicitSize > 0) preferred = implicitSize;
  } else if (text.endsWith(u'%') && available > 0) {
    preferred = QStringView(text).chopped(1).toDouble() * available / 100;
  }

  const auto availableLimit = available > 0 ? available : 8192;
  const auto upper = std::min(availableLimit, max.isValid() ? max.toInt() : 8192);
  const auto lower = std::min(upper, min.isValid() ? min.toInt() : 32);
  return qRound(std::clamp(preferred, static_cast<qreal>(lower), static_cast<qreal>(upper)));
}

bool hasPlacement(const QVariantMap &geometry) {
  return geometry.contains(QStringLiteral("anchor")) || geometry.contains(QStringLiteral("monitor")) ||
         geometry.contains(QStringLiteral("offsetX")) || geometry.contains(QStringLiteral("offsetY"));
}

QPoint position(const QVariantMap &geometry, const QRect &area, const QSize &size, QPoint fallback) {
  const auto anchor = geometry.value(QStringLiteral("anchor")).toString();
  if (!anchor.isEmpty()) {
    const auto space = area.size() - size;
    const int x = anchor.endsWith(u"left")    ? 0
                  : anchor.endsWith(u"right") ? space.width()
                                              : space.width() / 2;
    const int y = anchor.startsWith(u"top")      ? 0
                  : anchor.startsWith(u"bottom") ? space.height()
                                                 : space.height() / 2;
    fallback = area.topLeft() + QPoint(x, y);
  }

  const QPoint offset(geometry.value(QStringLiteral("offsetX")).toInt(),
                      geometry.value(QStringLiteral("offsetY")).toInt());
  const auto pos = fallback + offset;
  return {std::clamp(pos.x(), area.left(), std::max(area.left(), area.right() + 1 - size.width())),
          std::clamp(pos.y(), area.top(), std::max(area.top(), area.bottom() + 1 - size.height()))};
}
} // namespace launcherThemeGeometry
