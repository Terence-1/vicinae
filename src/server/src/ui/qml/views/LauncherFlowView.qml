pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import Vicinae

Item {
    id: root
    required property SectionListModel listModel
    required property LauncherAppearance appearance
    required property string flow
    property alias delegate: results.delegate
    readonly property bool horizontal: flow === "horizontal"
    readonly property var options: appearance.resultsStyle
    readonly property int spacing: options.spacing ?? 0
    readonly property int columns: horizontal ? Math.max(1, results.count) : Math.max(1, options.columns ?? Math.floor(width / (options.cellWidth ?? 160)))
    readonly property int horizontalWidth: Math.max(1, Math.min(width, options.cellWidth ?? Math.floor(width / (options.visibleCount ?? 4))))
    readonly property int cellContentWidth: Math.max(1, results.cellWidth - spacing)
    readonly property int cellContentHeight: Math.max(1, results.cellHeight - spacing)

    function select(resultRow) {
        if (resultRow < 0)
            return;
        const source = flowModel.sourceRow(resultRow);
        if (source >= 0 && source !== root.listModel.selectedIndex)
            root.listModel.setSelectedIndex(source);
        results.currentIndex = resultRow;
        results.positionViewAtIndex(resultRow, GridView.Contain);
    }

    function followModel() {
        const selected = flowModel.resultRow(root.listModel.selectedIndex);
        if (selected >= 0)
            root.select(selected);
        else if (results.count > 0)
            root.select(0);
    }

    function move(dx, dy) {
        root.select(flowModel.neighbor(results.currentIndex, dx, dy, root.columns));
        return true;
    }

    function moveLeft() {
        return root.move(-1, 0);
    }
    function moveRight() {
        return root.move(1, 0);
    }
    function moveUp() {
        return root.horizontal ? root.moveLeft() : root.move(0, -1);
    }
    function moveDown() {
        return root.horizontal ? root.moveRight() : root.move(0, 1);
    }
    function moveSection(direction) {
        root.select(flowModel.resultRow(root.listModel.nextSectionIndex(root.listModel.selectedIndex, direction)));
        return true;
    }
    function sourceRow(resultRow) {
        return flowModel.sourceRow(resultRow);
    }

    Component.onCompleted: Qt.callLater(root.followModel)

    LauncherFlowModel {
        id: flowModel
        sourceModel: root.listModel
        onModelReset: Qt.callLater(root.followModel)
    }

    Connections {
        target: root.listModel
        function onSelectedIndexChanged() {
            Qt.callLater(root.followModel);
        }
    }

    GridView {
        id: results
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        height: root.horizontal ? Math.min(root.height, cellHeight) : root.height
        model: flowModel
        flow: root.horizontal ? GridView.FlowTopToBottom : GridView.FlowLeftToRight
        cellWidth: root.horizontal ? root.horizontalWidth : Math.max(1, Math.floor(width / root.columns))
        cellHeight: (root.options.cellHeight ?? (root.horizontal ? root.appearance.rowHeight : 64)) + root.spacing
        clip: true
        keyNavigationEnabled: false
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: root.horizontal ? Flickable.HorizontalFlick : Flickable.VerticalFlick
        highlightMoveDuration: 0
        onCountChanged: Qt.callLater(root.followModel)

        WheelHandler {
            enabled: root.horizontal
            onWheel: event => {
                const delta = event.pixelDelta.x || event.pixelDelta.y || (event.angleDelta.x || event.angleDelta.y) / 2;
                results.contentX = Math.max(results.originX, Math.min(results.originX + results.contentWidth - results.width, results.contentX - delta));
                event.accepted = true;
            }
        }

        ScrollBar.horizontal: ViciScrollBar {
            policy: root.horizontal && root.options.scrollbarVisible !== false ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
        }
        ScrollBar.vertical: ViciScrollBar {
            policy: !root.horizontal && root.options.scrollbarVisible !== false ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
        }
    }

    LauncherVisualSlot {
        id: customEmpty
        anchors.fill: parent
        enabled: false
        component: results.count === 0 ? (Launcher.isLoading ? root.appearance.visuals.loadingContent : root.appearance.visuals.emptyContent) ?? null : null
        presentation: ({
                title: Launcher.isLoading ? qsTr("Loading…") : qsTr("No results"),
                description: "",
                foreground: root.appearance.foreground,
                muted: root.appearance.muted,
                fontFamily: root.appearance.fontFamily,
                fontSize: root.appearance.fontSize
            })
    }

    Loader {
        anchors.fill: parent
        active: results.count === 0 && !Launcher.isLoading && !customEmpty.loaded
        sourceComponent: EmptyView {}
    }
}
