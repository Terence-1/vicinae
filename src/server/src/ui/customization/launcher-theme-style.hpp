#pragma once
#include <QVariantMap>
#include <expected>

std::expected<QVariantMap, QString> validateLauncherStyle(const QVariantMap &style);
