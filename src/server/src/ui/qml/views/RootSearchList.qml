pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root
    required property SectionListModel cmdModel
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? fallbackAppearance
    readonly property string flow: appearance.resultsStyle.flow ?? "vertical"
    readonly property GenericListView vertical: view.item as GenericListView
    readonly property LauncherFlowView alternate: view.item as LauncherFlowView

    function moveUp() {
        return root.vertical?.moveUp() ?? root.alternate?.moveUp() ?? false;
    }
    function moveDown() {
        return root.vertical?.moveDown() ?? root.alternate?.moveDown() ?? false;
    }
    function moveLeft() {
        return root.alternate?.moveLeft() ?? false;
    }
    function moveRight() {
        return root.alternate?.moveRight() ?? false;
    }
    function moveSectionUp() {
        return root.vertical?.moveSectionUp() ?? root.alternate?.moveSection(-1) ?? false;
    }
    function moveSectionDown() {
        return root.vertical?.moveSectionDown() ?? root.alternate?.moveSection(1) ?? false;
    }

    LauncherAppearance {
        id: fallbackAppearance
    }

    Loader {
        id: view
        anchors.fill: parent
        sourceComponent: root.flow === "vertical" ? verticalView : alternateView
    }

    Component {
        id: verticalView
        GenericListView {
            model: root.cmdModel
            listModel: root.cmdModel
            autoWireModel: true
            preserveSelectionOnAttach: true
            selectFirstOnReset: root.cmdModel.selectFirstOnReset
            suppressEmpty: Launcher.isLoading

            delegate: RootSearchResult {
                width: ListView.view.width
                sourceRow: index
                listModel: root.cmdModel
            }
        }
    }

    Component {
        id: alternateView
        LauncherFlowView {
            id: flowView
            listModel: root.cmdModel
            appearance: root.appearance
            flow: root.flow

            delegate: RootSearchResult {
                width: flowView.cellContentWidth
                height: flowView.cellContentHeight
                sourceRow: flowView.sourceRow(index)
                listModel: root.cmdModel
                iconOnly: root.appearance.resultsStyle.iconsOnly ?? false
                inlineQuickAccess: true
            }
        }
    }
}
