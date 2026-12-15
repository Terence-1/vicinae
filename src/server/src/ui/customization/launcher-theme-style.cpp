#include <QColor>
#include <algorithm>
#include <array>
#include <cmath>
#include <ranges>
#include <span>

#include "launcher-theme-style.hpp"

namespace {
enum class Kind { Color, Text, Number, Pixels, Flag, ResultFlow, Dimension, Anchor };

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
    {"opacity", Kind::Number, 0, 1},
    {"blur", Kind::Flag},
    {"shadow", Kind::Flag},
    {"showDuration", Kind::Pixels, 0, 500},
});

constexpr auto GEOMETRY = std::to_array<Field>({
    {"width", Kind::Dimension, 32, 8192},
    {"height", Kind::Dimension, 32, 8192},
    {"minWidth", Kind::Pixels, 32, 8192},
    {"maxWidth", Kind::Pixels, 32, 8192},
    {"minHeight", Kind::Pixels, 32, 8192},
    {"maxHeight", Kind::Pixels, 32, 8192},
    {"anchor", Kind::Anchor},
    {"monitor", Kind::Text},
    {"offsetX", Kind::Pixels, -8192, 8192},
    {"offsetY", Kind::Pixels, -8192, 8192},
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

constexpr auto GRID = std::to_array<Field>({
    {"background", Kind::Color},
    {"selection", Kind::Color},
    {"hover", Kind::Color},
    {"selectionBorder", Kind::Color},
    {"hoverBorder", Kind::Color},
    {"foreground", Kind::Color},
    {"radius", Kind::Pixels, 0, 64},
    {"spacing", Kind::Pixels, 0, 32},
    {"padding", Kind::Pixels, 0, 64},
    {"scrollbarVisible", Kind::Flag},
});

constexpr auto FORM = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"muted", Kind::Color},
    {"border", Kind::Color},
    {"focusBorder", Kind::Color},
    {"radius", Kind::Pixels, 0, 32},
    {"spacing", Kind::Pixels, 0, 32},
    {"padding", Kind::Pixels, 0, 48},
});

constexpr auto DETAIL = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"muted", Kind::Color},
    {"padding", Kind::Pixels, 0, 48},
    {"spacing", Kind::Pixels, 0, 32},
});

constexpr auto PREVIEW = std::to_array<Field>({
    {"background", Kind::Color},
    {"foreground", Kind::Color},
    {"padding", Kind::Pixels, 0, 48},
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
    {"geometry", GEOMETRY},
    {"search", SEARCH},
    {"results", RESULTS},
    {"grid", GRID},
    {"form", FORM},
    {"detail", DETAIL},
    {"preview", PREVIEW},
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
  if (field.kind == Kind::Anchor) {
    constexpr auto anchors = std::to_array<QStringView>({
        u"top-left",
        u"top",
        u"top-right",
        u"left",
        u"center",
        u"right",
        u"bottom-left",
        u"bottom",
        u"bottom-right",
    });
    return std::ranges::find(anchors, value.toString()) != anchors.end() ? value : QVariant();
  }
  if (field.kind == Kind::Dimension && value.typeId() == QMetaType::QString) {
    const auto dimension = value.toString();
    if (dimension == u"content") return value;
    if (!dimension.endsWith(u'%')) return {};
    bool valid = false;
    const auto percent = QStringView(dimension).chopped(1).toDouble(&valid);
    return valid && percent >= 1 && percent <= 100 ? value : QVariant();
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
  const auto geometry = result.value(QStringLiteral("geometry")).toMap();
  for (const auto &[min, max] : {std::pair{QStringLiteral("minWidth"), QStringLiteral("maxWidth")},
                                 std::pair{QStringLiteral("minHeight"), QStringLiteral("maxHeight")}}) {
    if (geometry.contains(min) && geometry.contains(max) &&
        geometry.value(min).toInt() > geometry.value(max).toInt())
      return std::unexpected(QStringLiteral("style.geometry.%1 exceeds %2").arg(min, max));
  }
  return result;
}
