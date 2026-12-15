pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Text {
    id: root
    required property bool stacked
    required property bool invalid

    color: decoration.loaded ? "transparent" : decoration.foreground
    font.pointSize: decoration.appearance?.typography.pointSize ?? Theme.smallerFontSize

    Binding on font.family {
        value: decoration.appearance?.typography.family ?? ""
        when: decoration.appearance?.typography.family !== undefined
    }

    LauncherViewDecoration {
        id: decoration
        anchors.fill: parent
        slotName: "formLabel"
        foreground: appearance?.formMuted ?? Theme.textMuted
        values: ({
                title: root.text,
                stacked: root.stacked,
                invalid: root.invalid
            })
    }
}
