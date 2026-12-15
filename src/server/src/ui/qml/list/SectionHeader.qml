pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? fallbackAppearance
    height: appearance.sectionHeaderHeight
    visible: height > 0
    Accessible.role: Accessible.Heading
    Accessible.name: root.text

    LauncherAppearance {
        id: fallbackAppearance
    }

    required property string text
    property real leftPadding: 16

    LauncherVisualSlot {
        id: customSection
        anchors.fill: parent
        enabled: false
        Accessible.ignored: true
        component: root.visible ? root.appearance.visuals.sectionContent ?? null : null
        presentation: ({
                title: root.text,
                foreground: root.appearance.foreground,
                muted: root.appearance.muted,
                fontFamily: root.appearance.fontFamily,
                fontSize: root.appearance.fontSize
            })
    }

    Text {
        visible: !customSection.loaded
        Accessible.ignored: true
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: root.leftPadding
        anchors.rightMargin: root.leftPadding
        anchors.verticalCenter: parent.verticalCenter
        text: root.text
        color: root.appearance.muted
        font.family: root.appearance.fontFamily
        font.pointSize: root.appearance.typography.pointSize ?? Theme.smallerFontSize
        font.weight: Font.DemiBold
        elide: Text.ElideRight
    }
}
