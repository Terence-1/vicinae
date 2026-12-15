pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    required property string label
    required property var shortcutTokens
    property bool highlighted: false
    property bool backgrounded: false
    property color labelColor: Theme.foreground
    property color inactiveLabelColor: Theme.textMuted
    property string fontFamily: Theme.fontFamily

    signal clicked

    Accessible.role: Accessible.Button
    Accessible.name: root.label
    Accessible.onPressAction: root.clicked()

    readonly property bool hovered: mouseArea.containsMouse
    readonly property int horizontalPadding: 8
    readonly property int buttonHeight: 28

    implicitWidth: row.implicitWidth + 2 * horizontalPadding
    implicitHeight: buttonHeight

    Rectangle {
        anchors.fill: parent
        visible: root.hovered || root.backgrounded
        radius: 6
        color: Qt.rgba(Theme.listItemHoverBg.r, Theme.listItemHoverBg.g, Theme.listItemHoverBg.b, Config.windowOpacity)
    }

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 6

        Text {
            text: root.label
            color: root.highlighted ? root.labelColor : root.inactiveLabelColor
            font.family: root.fontFamily
            font.pointSize: Theme.smallerFontSize
            anchors.verticalCenter: parent.verticalCenter
        }

        ShortcutBadge {
            visible: root.shortcutTokens && root.shortcutTokens.length > 0
            tokens: root.shortcutTokens
            anchors.verticalCenter: parent.verticalCenter
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
