pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

QtObject {
    property var styleValues: ({})
    property var visuals: ({})
    property bool hasBackground: false
    property bool active: true
    readonly property var palette: styleValues.palette ?? ({})
    readonly property var typography: styleValues.typography ?? ({})
    readonly property var windowStyle: styleValues.window ?? ({})
    readonly property var searchStyle: styleValues.search ?? ({})
    readonly property var resultsStyle: styleValues.results ?? ({})
    readonly property var gridStyle: styleValues.grid ?? ({})
    readonly property var formStyle: styleValues.form ?? ({})
    readonly property var detailStyle: styleValues.detail ?? ({})
    readonly property var previewStyle: styleValues.preview ?? ({})
    readonly property var footerStyle: styleValues.footer ?? ({})
    readonly property var popupStyle: styleValues.popup ?? ({})

    property color defaultWindowBackground: Config.withAlpha(Theme.background, Config.windowOpacity)
    readonly property color windowBaseColor: windowStyle.background ?? palette.background ?? defaultWindowBackground
    readonly property color windowBackground: windowStyle.opacity === undefined ? windowBaseColor : Config.withAlpha(windowBaseColor, windowStyle.opacity)
    readonly property color windowBorderColor: windowStyle.borderColor ?? palette.border ?? Config.withAlpha(Theme.mainWindowBorder, Config.windowOpacity)
    readonly property int windowBorderWidth: windowStyle.borderWidth ?? Config.borderWidth
    readonly property int windowRadius: windowStyle.radius ?? Config.borderRounding
    property Component dividerComponent: null
    readonly property int searchBarHeight: searchStyle.height ?? 60
    property bool searchDividerVisible: true
    property bool overlaySearchBar: false
    property int defaultOuterBorderWidth: Theme.mainWindowOuterBorder.a > 0 ? 1 : 0
    readonly property int outerBorderWidth: windowStyle.borderWidth === 0 ? 0 : defaultOuterBorderWidth
    property int contentInset: windowBorderWidth + outerBorderWidth
    readonly property int leftInset: contentInset + (windowStyle.paddingLeft ?? 0)
    readonly property int topInset: contentInset + (windowStyle.paddingTop ?? 0)
    readonly property int rightInset: contentInset + (windowStyle.paddingRight ?? 0)
    readonly property int bottomInset: contentInset + (windowStyle.paddingBottom ?? 0)
    property bool floatingStatusBar: Config.floatingStatusBar
    property int contentBottomInset: 0

    readonly property color foreground: palette.foreground ?? Theme.foreground
    readonly property color muted: palette.muted ?? Theme.textMuted
    readonly property string fontFamily: typography.family ?? Theme.fontFamily
    readonly property real fontSize: typography.pointSize ?? Theme.regularFontSize

    readonly property color formForeground: formStyle.foreground ?? foreground
    readonly property color formMuted: formStyle.muted ?? muted
    readonly property color detailForeground: detailStyle.foreground ?? foreground
    readonly property color detailMuted: detailStyle.muted ?? muted
    readonly property color previewForeground: previewStyle.foreground ?? foreground
    readonly property color searchBackground: searchStyle.background ?? "transparent"
    readonly property color searchForeground: searchStyle.foreground ?? foreground
    readonly property color searchPlaceholder: searchStyle.placeholder ?? palette.muted ?? Theme.textPlaceholder
    readonly property color searchSelection: palette.selection ?? Theme.textSelectionBg
    readonly property color searchSelectedText: palette.selectedText ?? Theme.textSelectionFg
    readonly property string searchFontFamily: searchStyle.fontFamily ?? fontFamily
    readonly property real searchFontSize: searchStyle.fontSize ?? (fontSize * 1.2)

    readonly property int rowHeight: resultsStyle.height ?? 38
    readonly property int rowInset: resultsStyle.inset ?? defaultRowInset
    readonly property int rowRadius: resultsStyle.radius ?? 10
    readonly property int rowLeftPadding: resultsStyle.paddingLeft ?? defaultRowLeftPadding
    readonly property int rowRightPadding: resultsStyle.paddingRight ?? defaultRowRightPadding
    property int defaultRowInset: 6
    property int defaultRowLeftPadding: 12
    property int defaultRowRightPadding: 12
    property int rowTextSpacing: 6
    property int defaultSectionHeaderHeight: 30
    readonly property int sectionHeaderHeight: resultsStyle.sectionsVisible === false ? 0 : (resultsStyle.sectionHeight ?? defaultSectionHeaderHeight)
    readonly property color resultForeground: resultsStyle.foreground ?? foreground
    readonly property color resultMuted: resultsStyle.muted ?? muted
    readonly property string resultFontFamily: resultsStyle.fontFamily ?? fontFamily
    readonly property real resultFontSize: resultsStyle.fontSize ?? fontSize
    readonly property color selectedText: resultsStyle.selectedText ?? palette.selectedText ?? defaultSelectedText
    readonly property color selectedSecondaryText: resultsStyle.selectedText ?? palette.selectedText ?? resultsStyle.muted ?? palette.muted ?? defaultSelectedSecondaryText
    readonly property color hoveredText: resultsStyle.hoveredText ?? palette.hoveredText ?? defaultHoveredText
    readonly property color hoveredSecondaryText: resultsStyle.hoveredText ?? palette.hoveredText ?? resultsStyle.muted ?? palette.muted ?? defaultHoveredSecondaryText
    property color defaultSelectedText: Theme.listItemSelectionFg
    property color defaultSelectedSecondaryText: Theme.listItemSecondarySelectionFg
    property color defaultHoveredText: Theme.listItemHoverFg
    property color defaultHoveredSecondaryText: Theme.listItemSecondaryHoverFg
    readonly property color gridSelectionOutline: gridStyle.selectionBorder ?? defaultGridSelectionOutline
    readonly property color gridHoverOutline: gridStyle.hoverBorder ?? defaultGridHoverOutline
    property color defaultGridSelectionOutline: Theme.gridItemSelectionOutline
    property color defaultGridHoverOutline: Theme.gridItemHoverOutline
    property int gridSelectionBorderWidth: 2
    property int gridHoverBorderWidth: 2
    readonly property color gridFill: gridStyle.background ?? defaultGridFill
    readonly property color gridSelectionFill: gridStyle.selection ?? palette.selection ?? defaultGridSelectionFill
    readonly property color gridHoverFill: gridStyle.hover ?? palette.hover ?? defaultGridHoverFill
    property color defaultGridFill: Config.withAlpha(Theme.gridItemBackground, Config.surfaceOpacity)
    property color defaultGridSelectionFill: gridFill
    property color defaultGridHoverFill: gridFill
    property Component gridContentEffect: null
    readonly property color delegateBackdrop: hasBackground ? "transparent" : windowStyle.opacity !== undefined ? windowBackground : windowStyle.background ?? palette.background ?? defaultDelegateBackdrop
    property color defaultDelegateBackdrop: defaultWindowBackground
    readonly property color selectionFill: resultsStyle.selection ?? palette.selection ?? defaultSelectionFill
    readonly property color hoverFill: resultsStyle.hover ?? palette.hover ?? defaultHoverFill
    property color defaultSelectionFill: Config.withAlpha(Theme.listItemSelectionBg, Config.surfaceOpacity)
    property color defaultHoverFill: Config.withAlpha(Theme.listItemHoverBg, Config.surfaceOpacity)

    readonly property color footerBackground: footerStyle.background ?? palette.background ?? Config.withAlpha(Theme.statusBarBackground, (floatingStatusBar ? 0.78 : 1.0) * Config.windowOpacity)
    readonly property color footerForeground: footerStyle.foreground ?? foreground
    readonly property int footerHeight: footerStyle.height ?? 41
    readonly property var popupOverrides: ({
            background: popupStyle.background ?? windowStyle.background ?? palette.background,
            borderColor: popupStyle.borderColor ?? windowStyle.borderColor ?? palette.border,
            borderWidth: popupStyle.borderWidth ?? windowStyle.borderWidth,
            radius: popupStyle.radius ?? windowStyle.radius,
            selection: popupStyle.selection ?? resultsStyle.selection ?? palette.selection,
            hover: popupStyle.hover ?? resultsStyle.hover ?? palette.hover,
            selectedText: resultsStyle.selectedText ?? palette.selectedText,
            foreground: palette.foreground,
            muted: palette.muted,
            fontFamily: typography.family,
            fontSize: typography.pointSize,
            rowHeight: resultsStyle.height,
            rowRadius: resultsStyle.radius,
            rowInset: resultsStyle.inset
        })
}
