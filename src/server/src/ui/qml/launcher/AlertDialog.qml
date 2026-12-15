pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

ViciPopover {
    id: root
    surface: "dialog"
    frostedOpacity: 0.7
    x: Math.round((parent.width - width) / 2)
    y: Math.round((parent.height - height) / 2)
    width: 400
    contentWidth: availableWidth
    padding: 20
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    readonly property string textFamily: appearanceOverrides.fontFamily ?? Theme.fontFamily
    readonly property real textSize: appearanceOverrides.fontSize ?? Theme.regularFontSize
    readonly property real buttonHeight: Math.max(32, Math.ceil(buttonMetrics.height) + 8)
    property bool _confirmed: false
    property Item _focusedButton: null

    FontMetrics {
        id: buttonMetrics
        font.family: root.textFamily
        font.pointSize: root.textSize
    }

    onAboutToShow: {
        _confirmed = false;
        Qt.callLater(cancelBtn.forceActiveFocus);
    }
    onClosed: {
        if (!_confirmed)
            Launcher.alertModel.cancel();
    }
    onActiveFocusChanged: {
        if (!activeFocus && opened)
            close();
    }

    contentItem: ColumnLayout {
        spacing: 15

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            visible: Launcher.alertModel.iconSource !== ""
            Layout.preferredWidth: 44
            Layout.preferredHeight: 44
            radius: width / 2
            color: Launcher.alertModel.iconBadged ? Config.withAlpha(Launcher.alertModel.confirmColor, 0.14) : "transparent"

            ViciImage {
                anchors.centerIn: parent
                width: Launcher.alertModel.iconBadged ? 22 : 30
                height: width
                source: Launcher.alertModel.iconSource
            }
        }

        Text {
            Layout.fillWidth: true
            text: Launcher.alertModel.title
            color: root.appearanceOverrides.foreground ?? Theme.foreground
            font.family: root.textFamily
            font.pointSize: root.textSize + 2
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
        }

        Text {
            Layout.fillWidth: true
            text: Launcher.alertModel.message
            color: root.appearanceOverrides.muted ?? Theme.textMuted
            font.family: root.textFamily
            font.pointSize: root.textSize
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            visible: text !== ""
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            ViciButton {
                id: cancelBtn
                Layout.fillWidth: true
                implicitHeight: root.buttonHeight
                variant: "secondary"
                text: Launcher.alertModel.cancelText
                foreground: root.appearanceOverrides.foreground ?? Launcher.alertModel.cancelColor
                secondaryTint: root.appearanceOverrides.foreground ?? Theme.foreground
                fontFamily: root.textFamily
                fontSize: root.textSize
                focus: true
                activeFocusOnTab: true
                showFocus: root._focusedButton === cancelBtn
                onActiveFocusChanged: if (activeFocus)
                    root._focusedButton = cancelBtn
                onClicked: root.close()
                Keys.onRightPressed: confirmBtn.forceActiveFocus()
                Keys.onPressed: event => {
                    const nav = Keyboard.matchNavigation(event.key, event.modifiers);
                    if (nav === 4) {
                        confirmBtn.forceActiveFocus();
                        event.accepted = true;
                    }
                }
            }

            ViciButton {
                id: confirmBtn
                Layout.fillWidth: true
                implicitHeight: root.buttonHeight
                variant: "tinted"
                text: Launcher.alertModel.confirmText
                foreground: root.appearanceOverrides.foreground ?? Launcher.alertModel.confirmColor
                tint: Launcher.alertModel.confirmColor
                fontFamily: root.textFamily
                fontSize: root.textSize
                activeFocusOnTab: true
                showFocus: root._focusedButton === confirmBtn
                onActiveFocusChanged: if (activeFocus)
                    root._focusedButton = confirmBtn
                onClicked: {
                    root._confirmed = true;
                    Launcher.alertModel.confirm();
                    root.close();
                }
                Keys.onLeftPressed: cancelBtn.forceActiveFocus()
                Keys.onPressed: event => {
                    const nav = Keyboard.matchNavigation(event.key, event.modifiers);
                    if (nav === 3) {
                        cancelBtn.forceActiveFocus();
                        event.accepted = true;
                    }
                }
            }
        }
    }
}
