pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

LauncherVisualSlot {
    id: root
    required property string slotName
    property var values: ({})
    property color foreground: appearance?.foreground ?? Theme.foreground
    property color muted: appearance?.muted ?? Theme.textMuted
    property color surfaceColor: "transparent"
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? null

    enabled: false
    Accessible.ignored: true
    component: root.appearance ? (root.appearance.visuals[root.slotName] ?? null) : null
    presentation: component ? Object.assign({
        foreground: root.foreground,
        muted: root.muted,
        fontFamily: root.appearance.fontFamily,
        fontSize: root.appearance.fontSize
    }, root.values) : ({})

    Rectangle {
        anchors.fill: parent
        z: -1
        visible: root.surfaceColor.a > 0
        color: root.surfaceColor
    }
}
