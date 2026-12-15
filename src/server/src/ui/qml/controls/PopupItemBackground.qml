pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Loader {
    id: root

    property bool selected: false
    property bool hovered: false
    property bool nativeWindow: false
    property real radius: 0
    property PopupMaterialStyle style: null
    property var appearanceOverrides: ({})
    readonly property color selectedText: appearanceOverrides.selectedText ?? (nativeWindow && style ? style.selectedText : Theme.listItemSelectionFg)
    readonly property real backgroundOpacity: nativeWindow ? Config.popupOpacity : 0
    readonly property color surfaceColor: appearanceOverrides.background ?? "transparent"
    readonly property color backgroundFill: nativeWindow && surfaceColor.a > 0 ? surfaceColor : Config.withAlpha(Theme.popoverBackground, backgroundOpacity)
    readonly property var stateFill: selected ? appearanceOverrides.selection : hovered ? appearanceOverrides.hover : undefined
    sourceComponent: nativeWindow && style?.itemBackgroundComponent ? style.itemBackgroundComponent : defaultBackground

    Component {
        id: defaultBackground
        SourceBlendRect {
            radius: root.radius
            backgroundColor: root.backgroundFill
            color: {
                if (root.stateFill !== undefined)
                    return root.stateFill;
                if (root.selected || root.hovered)
                    return Config.withAlpha(root.selected ? Theme.listItemSelectionBg : Theme.listItemHoverBg, Config.popupSurfaceOpacity);
                return root.backgroundFill;
            }
        }
    }
}
