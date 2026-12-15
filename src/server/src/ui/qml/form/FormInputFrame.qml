import QtQuick
import Vicinae

Item {
    id: root

    property bool filled: false
    property bool hasError: false
    property bool focused: false
    property bool dimmed: false
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? null
    property real radius: appearance?.formStyle.radius ?? 8
    property alias opaque: background.opaque

    FormInputBackground {
        id: background
        anchors.fill: parent
        radius: root.radius
        filled: root.filled
        opacity: root.dimmed ? 0.5 : 1.0
    }

    Rectangle {
        anchors.fill: parent
        radius: root.radius
        color: "transparent"
        border.color: root.hasError ? FormInputStyle.errorBorder : root.focused ? (root.appearance?.formStyle.focusBorder ?? FormInputStyle.focusBorder) : (root.appearance?.formStyle.border ?? root.appearance?.palette.border ?? FormInputStyle.border)
        border.width: 1
        opacity: root.dimmed ? 0.5 : 1.0
    }
}
