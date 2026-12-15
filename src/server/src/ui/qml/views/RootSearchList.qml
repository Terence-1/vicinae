pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root
    required property SectionListModel cmdModel
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? fallbackAppearance
    readonly property string flow: appearance.resultsStyle.flow ?? "vertical"

    function moveUp() {
        return view.item?.moveUp() ?? false;
    }
    function moveDown() {
        return view.item?.moveDown() ?? false;
    }
    function moveLeft() {
        return root.flow !== "vertical" && (view.item as LauncherFlowView)?.moveLeft();
    }
    function moveRight() {
        return root.flow !== "vertical" && (view.item as LauncherFlowView)?.moveRight();
    }
    function moveSectionUp() {
        return root.flow === "vertical" ? (view.item as GenericListView)?.moveSectionUp() : (view.item as LauncherFlowView)?.moveSection(-1);
    }
    function moveSectionDown() {
        return root.flow === "vertical" ? (view.item as GenericListView)?.moveSectionDown() : (view.item as LauncherFlowView)?.moveSection(1);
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
