pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

SelectableDelegate {
    id: root
    height: root.appearance.rowHeight

    Accessible.role: Accessible.ListItem
    Accessible.name: itemTitle
    Accessible.description: itemSubtitle
    Accessible.selectable: true
    Accessible.selected: root.selected

    required property string itemTitle
    required property string itemSubtitle
    required property string itemIconSource
    required property string itemAlias
    property var itemShortcutTokens: []
    required property bool itemIsActive
    property var itemAccessory: []
    property string itemAccessoryColor: ""
    property bool iconOnly: false

    readonly property color titleColor: selected ? appearance.selectedText : hovered ? appearance.hoveredText : appearance.resultForeground
    readonly property color subtitleColor: selected ? appearance.selectedSecondaryText : hovered ? appearance.hoveredSecondaryText : appearance.resultMuted
    readonly property var accessories: {
        if (root.itemAccessory instanceof Array)
            return root.itemAccessory;
        if (typeof root.itemAccessory === "string" && root.itemAccessory !== "") {
            return [
                {
                    text: root.itemAccessory,
                    color: root.itemAccessoryColor,
                    fill: false
                }
            ];
        }
        return [];
    }

    LauncherVisualSlot {
        id: customResult
        anchors.fill: parent
        enabled: false
        clip: true
        Accessible.ignored: true
        component: root.appearance.visuals.resultContent ?? null
        presentation: ({
                title: root.itemTitle,
                subtitle: root.itemSubtitle,
                alias: root.itemAlias,
                hasIcon: root.itemIconSource !== "",
                shortcutTokens: root.itemShortcutTokens ?? [],
                accessories: root.accessories,
                active: root.itemIsActive,
                selected: root.selected,
                hovered: root.hovered,
                foreground: root.titleColor,
                muted: root.subtitleColor,
                fontFamily: root.appearance.resultFontFamily,
                fontSize: root.appearance.resultFontSize
            })
    }

    Item {
        parent: customResult.iconSlot ?? (root.iconOnly && !customResult.loaded ? centeredIcon : stockIcon)
        anchors.fill: parent
        visible: root.itemIconSource !== "" && (!customResult.loaded || customResult.iconSlot !== null)

        ViciImage {
            anchors.fill: parent
            source: root.itemIconSource
            safetyMargins: true
        }

        Rectangle {
            visible: root.itemIsActive
            width: 4
            height: 4
            radius: 2
            color: root.appearance.resultMuted
            anchors.top: parent.bottom
            anchors.topMargin: 1
            anchors.horizontalCenter: parent.horizontalCenter
        }
    }

    Item {
        id: centeredIcon
        anchors.centerIn: parent
        width: Math.min(36, root.height, root.width)
        height: width
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.appearance.rowLeftPadding
        anchors.rightMargin: root.appearance.rowRightPadding
        spacing: 10
        visible: !customResult.loaded && !root.iconOnly

        Item {
            id: stockIcon
            visible: root.itemIconSource !== ""
            Layout.preferredWidth: Math.min(26, root.height)
            Layout.preferredHeight: Layout.preferredWidth
            Layout.alignment: Qt.AlignVCenter
        }

        Item {
            id: textRow
            Layout.fillWidth: true
            Layout.minimumWidth: 100
            implicitHeight: titleText.implicitHeight

            readonly property real spacing: root.appearance.rowTextSpacing
            readonly property real shortcutLeadingSpace: 8
            readonly property real aliasSpace: (aliasBadge.visible ? aliasBadge.width + spacing : 0) + (shortcutBadge.visible ? shortcutBadge.width + spacing + shortcutLeadingSpace : 0)
            readonly property real availableForText: width - aliasSpace
            readonly property real subtitleReserved: subtitleText.visible ? Math.min(subtitleText.implicitWidth + spacing, availableForText * 0.5) : 0

            Text {
                id: titleText
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                width: Math.min(implicitWidth, textRow.availableForText - textRow.subtitleReserved)
                text: root.itemTitle
                color: root.titleColor
                font.family: root.appearance.resultFontFamily
                font.pointSize: root.appearance.resultFontSize
                elide: Text.ElideRight
                maximumLineCount: 1
            }

            Text {
                id: subtitleText
                visible: root.itemSubtitle !== ""
                anchors.left: titleText.right
                anchors.leftMargin: visible ? textRow.spacing : 0
                anchors.baseline: titleText.baseline
                width: Math.min(implicitWidth, Math.max(0, textRow.availableForText - titleText.width - textRow.spacing))
                text: root.itemSubtitle
                color: root.subtitleColor
                font.family: root.appearance.resultFontFamily
                font.pointSize: root.appearance.resultFontSize
                elide: Text.ElideRight
                maximumLineCount: 1
            }

            TextBadge {
                id: aliasBadge
                visible: root.itemAlias !== ""
                anchors.left: subtitleText.visible ? subtitleText.right : titleText.right
                anchors.leftMargin: visible ? textRow.spacing : 0
                anchors.verticalCenter: parent.verticalCenter
                text: root.itemAlias
            }

            ShortcutBadge {
                id: shortcutBadge
                visible: (root.itemShortcutTokens?.length ?? 0) > 0
                anchors.left: aliasBadge.visible ? aliasBadge.right : (subtitleText.visible ? subtitleText.right : titleText.right)
                anchors.leftMargin: visible ? textRow.spacing + textRow.shortcutLeadingSpace : 0
                anchors.verticalCenter: parent.verticalCenter
                tokens: root.itemShortcutTokens ?? []
            }
        }

        ListAccessoryRow {
            accessories: root.accessories
            defaultColor: root.subtitleColor
            Layout.fillWidth: true
            Layout.minimumWidth: 0
            Layout.maximumWidth: implicitWidth
            Layout.alignment: Qt.AlignVCenter
            clip: true
            opacity: root.quickAccessActive ? 0 : 1

            Behavior on opacity {
                NumberAnimation {
                    duration: 120
                    easing.type: Easing.OutCubic
                }
            }
        }
    }
}
