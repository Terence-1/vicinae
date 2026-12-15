#pragma once
#include <QRect>
#include <QVariantMap>

namespace launcherThemeGeometry {
int dimension(const QVariantMap &geometry, bool horizontal, int fallback, int available, qreal implicitSize);
bool hasPlacement(const QVariantMap &geometry);
QPoint position(const QVariantMap &geometry, const QRect &area, const QSize &size, QPoint fallback);
} // namespace launcherThemeGeometry
