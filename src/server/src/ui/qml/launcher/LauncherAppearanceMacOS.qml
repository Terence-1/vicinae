pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

LauncherAppearance {
    defaultWindowBackground: MaterialColorsMacOS.tint(Theme.background, Config.windowOpacity)
    dividerComponent: ContentDividerMacOS {}
    searchDividerVisible: false
    overlaySearchBar: true
    contentInset: 0
    floatingStatusBar: true
    contentBottomInset: 24
    defaultRowInset: 8
    defaultRowLeftPadding: 14
    defaultRowRightPadding: 16
    rowTextSpacing: 10
    defaultSectionHeaderHeight: 24
    defaultSelectedText: Config.blurEnabled ? Theme.foreground : Theme.listItemSelectionFg
    defaultSelectedSecondaryText: Config.blurEnabled ? Theme.textMuted : Theme.listItemSecondarySelectionFg
    defaultHoveredText: Config.blurEnabled ? Theme.foreground : Theme.listItemHoverFg
    defaultHoveredSecondaryText: Config.blurEnabled ? Theme.textMuted : Theme.listItemSecondaryHoverFg
    defaultGridSelectionOutline: {
        if (!Config.blurEnabled)
            return Config.withAlpha(Theme.foreground, Theme.isDark ? 0.72 : 0.5);
        return Config.withAlpha(Theme.foreground, Theme.isDark ? (active ? 0.32 : 0.18) : (active ? 0.26 : 0.14));
    }
    defaultGridHoverOutline: Config.withAlpha(Theme.foreground, Config.blurEnabled ? (Theme.isDark ? 0.12 : 0.10) : (Theme.isDark ? 0.28 : 0.22))
    gridSelectionBorderWidth: Config.blurEnabled ? 1 : 2
    gridHoverBorderWidth: Config.blurEnabled ? 1 : 2
    defaultGridFill: Config.blurEnabled ? Config.withAlpha(Theme.foreground, Theme.isDark ? 0.025 : 0.02) : Config.withAlpha(Qt.tint(Theme.gridItemBackground, Config.withAlpha(Theme.foreground, Theme.isDark ? 0.07 : 0.02)), Config.surfaceOpacity)
    defaultGridSelectionFill: Config.blurEnabled ? MaterialColorsMacOS.selection(active) : gridFill
    defaultGridHoverFill: Config.blurEnabled ? MaterialColorsMacOS.hover : gridFill
    gridContentEffect: RoundedClipMacOS {}
    defaultDelegateBackdrop: "transparent"
    defaultSelectionFill: Config.blurEnabled ? MaterialColorsMacOS.selection(active) : Config.withAlpha(Theme.listItemSelectionBg, Config.surfaceOpacity)
    defaultHoverFill: Config.blurEnabled ? MaterialColorsMacOS.hover : Config.withAlpha(Theme.foreground, Theme.isDark ? 0.055 : 0.035)
}
