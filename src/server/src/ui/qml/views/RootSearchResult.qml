pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Loader {
    id: delegateLoader
    required property SectionListModel listModel
    required property int sourceRow
    property bool iconOnly: false
    property bool inlineQuickAccess: false
    readonly property bool selected: listModel.selectedIndex === sourceRow

    function select() {
        if (!delegateLoader.selected)
            delegateLoader.listModel.setSelectedIndex(delegateLoader.sourceRow);
    }

    required property int index
    required property bool isSection
    required property bool isSelectable
    required property int quickAccessIndex
    required property string sectionName
    required property string title
    required property string subtitle
    required property string iconSource
    required property string alias
    required property var shortcutTokens
    required property bool isActive
    required property string accessoryText
    required property string accessoryColor
    required property bool isCalculator
    required property string calcQuestion
    required property string calcQuestionUnit
    required property string calcAnswer
    required property string calcAnswerUnit
    required property bool isFile
    required property bool isColor
    required property string colorValue
    required property string colorNotation
    required property bool isDraggable

    sourceComponent: {
        if (isSection)
            return sectionComponent;
        if (isCalculator)
            return calculatorComponent;
        if (isColor)
            return colorComponent;
        return itemComponent;
    }

    ShortcutBadge {
        anchors.right: parent.right
        anchors.rightMargin: 8
        anchors.verticalCenter: parent.verticalCenter
        z: 1
        visible: delegateLoader.inlineQuickAccess && delegateLoader.quickAccessIndex >= 0 && Launcher.commandHeld && !Launcher.alertModel.visible && !Launcher.actionPanel.open && !Launcher.footerPanel.open && !Launcher.hasOverlay
        tokens: visible ? Keyboard.tokens(delegateLoader.quickAccessIndex === 9 ? Qt.Key_0 : Qt.Key_1 + delegateLoader.quickAccessIndex, Qt.ControlModifier) : []
    }

    Component {
        id: sectionComponent
        SectionHeader {
            width: delegateLoader.width
            text: delegateLoader.sectionName
        }
    }

    Component {
        id: calculatorComponent
        CalculatorResultDelegate {
            width: delegateLoader.width
            calcQuestion: delegateLoader.calcQuestion
            calcQuestionUnit: delegateLoader.calcQuestionUnit
            calcAnswer: delegateLoader.calcAnswer
            calcAnswerUnit: delegateLoader.calcAnswerUnit
            quickAccessIndex: delegateLoader.quickAccessIndex
            selected: delegateLoader.selected
            onClicked: delegateLoader.select()
            onActivated: {
                delegateLoader.select();
                delegateLoader.listModel.activateSelected();
            }
        }
    }

    Component {
        id: colorComponent
        ColorResultDelegate {
            width: delegateLoader.width
            colorInput: delegateLoader.title
            colorValue: delegateLoader.colorValue
            colorNotation: delegateLoader.colorNotation
            quickAccessIndex: delegateLoader.quickAccessIndex
            selected: delegateLoader.selected
            onClicked: delegateLoader.select()
            onActivated: {
                delegateLoader.select();
                delegateLoader.listModel.activateSelected();
            }
        }
    }

    Component {
        id: itemComponent
        ListItemDelegate {
            width: delegateLoader.width
            itemTitle: delegateLoader.title
            itemSubtitle: delegateLoader.subtitle
            itemIconSource: delegateLoader.iconSource
            itemAlias: delegateLoader.alias
            itemShortcutTokens: delegateLoader.shortcutTokens
            itemIsActive: delegateLoader.isActive
            itemAccessory: delegateLoader.accessoryText
            itemAccessoryColor: delegateLoader.accessoryColor
            quickAccessIndex: delegateLoader.quickAccessIndex
            selected: delegateLoader.selected
            iconOnly: delegateLoader.iconOnly
            draggable: delegateLoader.isDraggable
            onClicked: delegateLoader.select()
            onActivated: {
                delegateLoader.select();
                delegateLoader.listModel.activateSelected();
            }
            onDragRequested: function (source) {
                delegateLoader.select();
                delegateLoader.listModel.startDrag(delegateLoader.sourceRow, source);
            }
        }
    }
}
