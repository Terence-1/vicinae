#include <QColor>
#include <algorithm>
#include <array>
#include <cmath>
#include <ranges>
#include <span>

#include "launcher-theme-style.hpp"

namespace {
enum class Kind { Color, Text, Number, Pixels, Flag, ResultFlow };

struct Field {
  const char *name;
  Kind kind;
  double minimum = 0;
  double maximum = 0;
};

constexpr auto PALETTE = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"muted", Kind::Color},
    {"border", Kind::Color},
    {"selection", Kind::Color},
    {"selectedText", Kind::Color},
    {"hover", Kind::Color},
    {"hoveredText", Kind::Color},
});

constexpr auto TYPOGRAPHY = std::to_array<Field>({
    {"family", Kind::Text},
    {"pointSize", Kind::Number, 6, 36},
});

constexpr auto WINDOW = std::to_array<Field>({
    {"background", Kind::Color},
    {"borderColor", Kind::Color},
    {"borderWidth", Kind::Pixels, 0, 12},
    {"radius", Kind::Pixels, 0, 64},
    {"paddingLeft", Kind::Pixels, 0, 64},
    {"paddingTop", Kind::Pixels, 0, 64},
    {"paddingRight", Kind::Pixels, 0, 64},
    {"paddingBottom", Kind::Pixels, 0, 64},
});

constexpr auto SEARCH = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"placeholder", Kind::Color},
    {"height", Kind::Pixels, 28, 128},
    {"paddingLeft", Kind::Pixels, 0, 80},
    {"paddingRight", Kind::Pixels, 0, 80},
    {"fontFamily", Kind::Text},
    {"fontSize", Kind::Number, 6, 36},
});

constexpr auto RESULTS = std::to_array<Field>({
    {"foreground", Kind::Color},
    {"muted", Kind::Color},
    {"selection", Kind::Color},
    {"selectedText", Kind::Color},
    {"hover", Kind::Color},
    {"hoveredText", Kind::Color},
    {"height", Kind::Pixels, 24, 128},
    {"radius", Kind::Pixels, 0, 64},
    {"inset", Kind::Pixels, 0, 64},
    {"paddingLeft", Kind::Pixels, 0, 80},
    {"paddingRight", Kind::Pixels, 0, 80},
    {"fontFamily", Kind::Text},
    {"fontSize", Kind::Number, 6, 36},
    {"spacing", Kind::Pixels, 0, 32},
    {"sectionHeight", Kind::Pixels, 12, 80},
    {"sectionsVisible", Kind::Flag},
    {"scrollbarVisible", Kind::Flag},
    {"flow", Kind::ResultFlow},
    {"columns", Kind::Pixels, 1, 24},
    {"cellWidth", Kind::Pixels, 24, 600},
    {"cellHeight", Kind::Pixels, 24, 512},
    {"visibleCount", Kind::Pixels, 1, 30},
    {"iconsOnly", Kind::Flag},
});

constexpr auto FOOTER = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"height", Kind::Pixels, 28, 80},
});

constexpr auto POPUP = std::to_array<Field>({
    {"background", Kind::Color},
    {"borderColor", Kind::Color},
    {"borderWidth", Kind::Pixels, 0, 12},
    {"radius", Kind::Pixels, 0, 64},
    {"selection", Kind::Color},
    {"hover", Kind::Color},
});

struct Group {
  const char *name;
  std::span<const Field> fields;
};

constexpr auto GROUPS = std::to_array<Group>({
    {"palette", PALETTE},
    {"typography", TYPOGRAPHY},
    {"window", WINDOW},
    {"search", SEARCH},
    {"results", RESULTS},
    {"footer", FOOTER},
    {"popup", POPUP},
});

QVariant checkedValue(const Field &field, const QVariant &value) {
  if (field.kind == Kind::Flag) return value.typeId() == QMetaType::Bool ? value : QVariant();
  if (field.kind == Kind::ResultFlow) {
    const auto flow = value.toString();
    return flow == u"vertical" || flow == u"horizontal" || flow == u"grid" ? QVariant(flow) : QVariant();
  }
  if (field.kind == Kind::Color) {
    const auto color =
        value.typeId() == QMetaType::QColor ? value.value<QColor>() : QColor::fromString(value.toString());
    return color.isValid() ? QVariant(color) : QVariant();
  }
  if (field.kind == Kind::Text) {
    return value.typeId() == QMetaType::QString && !value.toString().trimmed().isEmpty() ? value : QVariant();
  }
  if (value.typeId() != QMetaType::Int && value.typeId() != QMetaType::Double &&
      value.typeId() != QMetaType::Float)
    return {};
  const auto number = value.toDouble();
  if (!std::isfinite(number) || number < field.minimum || number > field.maximum) return {};
  if (field.kind == Kind::Number) return number;
  return std::trunc(number) == number ? QVariant(static_cast<int>(number)) : QVariant();
}
} // namespace

std::expected<QVariantMap, QString> validateLauncherStyle(const QVariantMap &style) {
  QVariantMap result;
  for (auto group = style.cbegin(); group != style.cend(); ++group) {
    const auto definition = std::ranges::find_if(
        GROUPS, [&](const auto &entry) { return group.key() == QLatin1String(entry.name); });
    if (definition == GROUPS.end())
      return std::unexpected(QStringLiteral("Unknown launcher style group: %1").arg(group.key()));
    if (group.value().typeId() != QMetaType::QVariantMap)
      return std::unexpected(QStringLiteral("Expected a map for style.%1").arg(group.key()));
    const auto fields = group.value().toMap();
    QVariantMap validated;
    for (auto field = fields.cbegin(); field != fields.cend(); ++field) {
      const auto entry = std::ranges::find_if(
          definition->fields, [&](const auto &item) { return field.key() == QLatin1String(item.name); });
      if (entry == definition->fields.end())
        return std::unexpected(
            QStringLiteral("Unknown launcher style property: %1.%2").arg(group.key(), field.key()));
      const auto value = checkedValue(*entry, field.value());
      if (!value.isValid())
        return std::unexpected(QStringLiteral("Invalid value for style.%1.%2").arg(group.key(), field.key()));
      validated.insert(field.key(), value);
    }
    result.insert(group.key(), validated);
  }
  return result;
}
