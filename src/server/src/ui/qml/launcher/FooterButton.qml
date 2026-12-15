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
    property color hoverBackground: Config.withAlpha(Theme.listItemHoverBg, Config.windowOpacity)
    property string fontFamily: Theme.fontFamily
    property real fontSize: Theme.smallerFontSize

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
        color: root.hoverBackground
    }

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 6

        Text {
            text: root.label
            color: root.highlighted ? root.labelColor : root.inactiveLabelColor
            font.family: root.fontFamily
            font.pointSize: root.fontSize
            anchors.verticalCenter: parent.verticalCenter
        }

        ShortcutBadge {
            visible: root.shortcutTokens && root.shortcutTokens.length > 0
            tokens: root.shortcutTokens
            contentColor: root.labelColor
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
