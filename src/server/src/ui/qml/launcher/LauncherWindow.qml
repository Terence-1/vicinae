pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Window
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Effects
import Vicinae
import Vicinae.Ui as Ui

LauncherWindowBase {
    id: root

    property int cornerRadius: appearance.windowRadius
    property bool blurEnabled: appearance.windowStyle.blur ?? Config.blurEnabled
    property bool shadowEnabled: shadowPadding > 0
    property color csdShadowColor: Config.withAlpha(Theme.csdShadowColor, Theme.csdShadowColor.a * Config.windowOpacity)
    property bool nativeChrome: false
    property bool autoPlaceOnShow: true
    property Component contentEffect: null
    property Component searchBarComponent: SearchBar {
        commandView: root.commandView
        appearance: root.appearance
    }
    property Component statusBarComponent: LauncherStatusBar {
        backdrop: root.popupBackdrop
        windowRadius: root.cornerRadius
        windowHeight: root._h
        windowWidth: root._w
        inset: root.appearance.contentInset
        appearance: root.appearance
    }
    readonly property Item commandView: (commandStack.currentItem as LauncherPage)?.view ?? null
    readonly property Item pageHeader: (commandView as LauncherView)?.header ?? null
    readonly property Item pageFooter: (commandView as LauncherView)?.footer ?? null
    readonly property Ui.LauncherTheme activeTheme: Launcher.theme?.layoutItem && Launcher.atRoot && !Launcher.compacted && !Launcher.hasOverlay ? Launcher.theme : null
    readonly property bool showStandardFooter: Launcher.statusBarVisible && (!activeTheme || activeTheme.footerRegion !== null)
    readonly property Item footerPopupAnchor: floatingStatusBar.visible ? ((floatingStatusBar.item as LauncherStatusBar)?.popupAnchor ?? floatingStatusBar) : bottomPopupAnchor
    headerVisible: pageHeader !== null || Launcher.searchVisible
    headerHeight: pageHeader?.implicitHeight ?? root.appearance.searchBarHeight
    statusBarOverlap: !activeTheme && floatingStatusBar.visible && root.appearance.floatingStatusBar ? floatingStatusBar.height - root.appearance.contentInset : 0
    statusBarTop: frameOrigin.y + shadowPadding + floatingStatusBar.y
    popupBackdrop: contentArea
    signal aboutToShow
    signal shown

    onActiveThemeChanged: Qt.callLater(root.restoreThemeFocus)

    function restoreThemeFocus() {
        if (root.active && Launcher.atRoot && !Launcher.hasOverlay && !Launcher.alertModel.visible && !Launcher.actionPanel.open && !Launcher.footerPanel.open)
            searchBar.focusInput(false);
    }

    readonly property Item themeLayout: Launcher.atRoot && !Launcher.hasOverlay ? Launcher.theme?.layoutItem ?? null : null
    readonly property var themeGeometry: Launcher.atRoot && !Launcher.hasOverlay ? Launcher.theme?.styleValues.geometry ?? ({}) : ({})
    readonly property bool hasThemeGeometry: Object.keys(themeGeometry).length > 0
    readonly property real preferredWidth: (themeLayout?.implicitWidth ?? 0) > 0 ? themeLayout.implicitWidth + appearance.leftInset + appearance.rightInset : 0
    readonly property real preferredHeight: (themeLayout?.implicitHeight ?? 0) > 0 ? themeLayout.implicitHeight + appearance.topInset + appearance.bottomInset : 0
    readonly property int _w: Launcher.overrideWidth || Launcher.themeDimension(themeGeometry, true, Config.windowWidth, Launcher.themeWorkArea.width, preferredWidth)
    readonly property int _h: Launcher.overrideHeight || Launcher.themeDimension(themeGeometry, false, Config.windowHeight, Launcher.themeWorkArea.height, preferredHeight)
    readonly property size launcherContentSize: Qt.size(_w, _h)
    readonly property int _contentH: Launcher.compacted ? root.appearance.searchBarHeight + root.appearance.topInset + root.appearance.bottomInset : root._h
    readonly property int expandedHeight: root._h + 2 * shadowPadding
    property point frameOrigin: Qt.point(0, 0)
    property size frameSize: Qt.size(width, height)
    readonly property rect launcherRect: Qt.rect(frameOrigin.x + shadowPadding, frameOrigin.y + shadowPadding, _w, Launcher.compacted ? _contentH : _h)
    property bool sceneDragGuides: false
    property bool popupsCanLeave: false
    property int dragModifier: Qt.ControlModifier

    onThemeGeometryChanged: if (visible)
        Qt.callLater(Launcher.prepareShow)

    Binding {
        target: root.appearance
        property: "styleValues"
        value: Launcher.theme?.styleValues ?? ({})
    }

    Binding {
        target: root.appearance
        property: "visuals"
        value: Launcher.theme?.visuals ?? ({})
    }

    Binding {
        target: root.appearance
        property: "hasBackground"
        value: (Launcher.theme?.backgroundItem ?? null) !== null
    }

    width: root._w + 2 * shadowPadding
    height: expandedHeight
    minimumWidth: root._w + 2 * shadowPadding
    maximumWidth: root._w + 2 * shadowPadding
    minimumHeight: expandedHeight
    maximumHeight: expandedHeight
    title: qsTr("Vicinae Launcher")
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    color: "transparent"
    visible: false

    WindowMaterial.enabled: root.blurEnabled && !root.nativeChrome
    WindowMaterial.radius: root.cornerRadius
    WindowMaterial.region: launcherRect

    Item {
        id: frame
        x: root.frameOrigin.x
        y: root.frameOrigin.y
        width: root.frameSize.width
        height: root.frameSize.height

        NumberAnimation on opacity {
            id: entrance
            running: false
            from: 0
            to: 1
            duration: root.appearance.windowStyle.showDuration ?? 0
            easing.type: Easing.OutCubic
        }

        Item {
            id: shadowMask
            width: frame.width
            height: frame.height
            visible: false
            layer.enabled: true

            Rectangle {
                x: root.shadowPadding
                y: root.shadowPadding
                width: root._w
                height: root._contentH
                radius: root.cornerRadius
                color: "white"
            }
        }

        Item {
            id: shadowCaster
            anchors.fill: parent
            visible: root.shadowEnabled && !root.nativeChrome

            RectangularShadow {
                x: root.shadowPadding
                y: root.shadowPadding
                width: root._w
                height: root._contentH
                radius: root.cornerRadius
                blur: root.shadowPadding
                color: root.csdShadowColor
            }

            layer.enabled: root.shadowEnabled && !root.nativeChrome
            layer.effect: MultiEffect {
                maskEnabled: true
                maskInverted: true
                maskSource: shadowMask
            }
        }

        Item {
            id: content
            x: root.shadowPadding
            y: root.shadowPadding
            width: root._w
            height: root._h

            Rectangle {
                visible: Launcher.compacted
                width: root._w
                height: root._contentH
                radius: root.cornerRadius
                color: root.appearance.windowBackground
            }

            SourceBlendRect {
                visible: Launcher.compacted && !root.nativeChrome
                width: root._w
                height: root._contentH
                radius: root.cornerRadius
                overlay: true
                borderColor: root.appearance.windowBorderColor
                borderWidth: root.appearance.windowBorderWidth
                outerBorderColor: Config.withAlpha(Theme.mainWindowOuterBorder, Theme.mainWindowOuterBorder.a * Config.windowOpacity)
                outerBorderWidth: root.appearance.outerBorderWidth
            }

            Rectangle {
                visible: !Launcher.compacted
                width: root._w
                height: root._h
                radius: root.cornerRadius
                color: root.appearance.windowBackground
            }

            Item {
                id: backgroundSlot
                width: content.width
                height: root._contentH
                visible: root.appearance.hasBackground
                enabled: false
                clip: true
                Accessible.ignored: true
                layer.enabled: visible && root.cornerRadius > 0
                layer.effect: MultiEffect {
                    autoPaddingEnabled: false
                    maskEnabled: true
                    maskSource: backgroundMask
                }

                Rectangle {
                    id: backgroundMask
                    anchors.fill: parent
                    visible: false
                    radius: root.cornerRadius
                    layer.enabled: backgroundSlot.layer.enabled
                }

                Binding {
                    target: Launcher.theme?.backgroundItem ?? null
                    property: "parent"
                    value: backgroundSlot
                }

                Binding {
                    target: Launcher.theme?.backgroundItem ?? null
                    property: "width"
                    value: backgroundSlot.width
                }

                Binding {
                    target: Launcher.theme?.backgroundItem ?? null
                    property: "height"
                    value: backgroundSlot.height
                }
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.leftMargin: root.appearance.leftInset
                anchors.topMargin: root.appearance.topInset
                anchors.rightMargin: root.appearance.rightInset
                anchors.bottomMargin: root.appearance.bottomInset
                spacing: 0
                visible: !root.activeTheme && !Launcher.hasOverlay

                Item {
                    Layout.fillWidth: true
                    Layout.preferredHeight: root.headerOverlap > 0 ? 0 : root.headerHeight
                    visible: root.headerVisible
                }

                HorizontalLoadingBar {
                    Layout.fillWidth: true
                    implicitHeight: Launcher.searchVisible ? 1 : 0
                    visible: Launcher.searchVisible && !Launcher.compacted
                    loading: Launcher.isLoading
                    dividerVisible: root.appearance.searchDividerVisible
                }

                Item {
                    id: contentViewport
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                }
            }

            Item {
                id: themeViewport
                anchors.fill: parent
                anchors.leftMargin: root.appearance.leftInset
                anchors.topMargin: root.appearance.topInset
                anchors.rightMargin: root.appearance.rightInset
                anchors.bottomMargin: root.appearance.bottomInset
                visible: root.activeTheme !== null

                Binding {
                    target: root.activeTheme?.layoutItem ?? null
                    property: "parent"
                    value: themeViewport
                }

                Binding {
                    target: root.activeTheme?.layoutItem ?? null
                    property: "width"
                    value: themeViewport.width
                }

                Binding {
                    target: root.activeTheme?.layoutItem ?? null
                    property: "height"
                    value: themeViewport.height
                }
            }

            Item {
                id: scrollViewport
                parent: root.activeTheme?.resultsRegion ?? contentViewport
                anchors.fill: parent
                anchors.bottomMargin: !root.activeTheme && (root.contentEffect === null || !root.appearance.floatingStatusBar) && floatingStatusBar.visible ? floatingStatusBar.height - root.appearance.contentInset : 0
                clip: true

                Item {
                    id: contentArea
                    objectName: "contentArea"
                    width: scrollViewport.width
                    height: !root.activeTheme && root.appearance.floatingStatusBar ? contentViewport.height : scrollViewport.height
                    layer.enabled: !root.activeTheme && root.contentEffect !== null
                    layer.effect: root.contentEffect

                    StackView {
                        id: commandStack
                        anchors.fill: parent
                        visible: !Launcher.compacted
                    }
                }
            }

            Loader {
                id: searchBar
                parent: root.activeTheme?.searchRegion ?? content
                x: root.activeTheme ? 0 : root.appearance.leftInset
                y: root.activeTheme ? 0 : root.appearance.topInset
                width: root.activeTheme ? parent.width : parent.width - root.appearance.leftInset - root.appearance.rightInset
                height: root.activeTheme ? parent.height : root.headerHeight
                visible: root.headerVisible && !Launcher.hasOverlay
                enabled: !Launcher.alertModel.visible
                active: root.pageHeader === null
                sourceComponent: root.searchBarComponent

                Binding {
                    target: root.pageHeader
                    property: "parent"
                    value: searchBar
                    when: root.pageHeader !== null
                    restoreMode: Binding.RestoreBindingOrValue
                }

                Binding {
                    target: root.pageHeader
                    property: "width"
                    value: searchBar.width
                    when: root.pageHeader !== null
                    restoreMode: Binding.RestoreBindingOrValue
                }

                function focusInput(selectText = true) {
                    if (Launcher.searchVisible)
                        (item as SearchBar)?.focusInput(selectText);
                    else
                        (commandStack.currentItem as LauncherPage)?.restoreFocus();
                }
            }

            HorizontalLoadingBar {
                parent: root.activeTheme?.searchRegion ?? content
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                visible: root.activeTheme !== null && Launcher.searchVisible
                loading: Launcher.isLoading
                dividerVisible: root.appearance.searchDividerVisible
            }

            Loader {
                id: floatingStatusBar
                parent: root.activeTheme?.footerRegion ?? content
                visible: !Launcher.compacted && !Launcher.hasOverlay && (root.pageFooter !== null || root.showStandardFooter)
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: root.activeTheme?.footerRegion ? parent.height : (root.pageFooter?.implicitHeight ?? (item as Item)?.implicitHeight ?? 0)
                active: root.showStandardFooter && root.pageFooter === null
                sourceComponent: root.statusBarComponent

                Binding {
                    target: root.pageFooter
                    property: "parent"
                    value: floatingStatusBar
                    when: root.pageFooter !== null
                    restoreMode: Binding.RestoreBindingOrValue
                }

                Binding {
                    target: root.pageFooter
                    property: "width"
                    value: floatingStatusBar.width
                    when: root.pageFooter !== null
                    restoreMode: Binding.RestoreBindingOrValue
                }
            }

            Item {
                id: bottomPopupAnchor
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
            }

            SourceBlendRect {
                visible: !Launcher.compacted && !root.nativeChrome
                anchors.fill: parent
                radius: root.cornerRadius
                overlay: true
                borderColor: root.appearance.windowBorderColor
                borderWidth: root.appearance.windowBorderWidth
                outerBorderColor: Config.withAlpha(Theme.mainWindowOuterBorder, Theme.mainWindowOuterBorder.a * Config.windowOpacity)
                outerBorderWidth: root.appearance.outerBorderWidth
            }

            Loader {
                id: overlayLoader
                anchors.fill: parent
                anchors.margins: root.appearance.contentInset
                visible: Launcher.hasOverlay

                onLoaded: (item as Item)?.forceActiveFocus()
            }

            ActionPanelPopover {
                id: actionPanelPopover
                parent: root.footerPopupAnchor
                controller: Launcher.actionPanel
                appearanceOverrides: root.appearance.popupOverrides
                maxHeight: Math.round(frame.height * 0.55)
            }

            ActionPanelPopover {
                id: footerMenuPopover
                parent: root.footerPopupAnchor
                controller: Launcher.footerPanel
                appearanceOverrides: root.appearance.popupOverrides
                alignLeft: true
                maxHeight: Math.round(frame.height * 0.55)
            }

            MouseArea {
                id: modalScrim
                anchors.fill: parent
                z: 200
                enabled: Launcher.alertModel.visible
                visible: dim.opacity > 0
                hoverEnabled: true
                acceptedButtons: Qt.AllButtons
                onClicked: alertDialog.close()
                onWheel: function (wheel) {
                    wheel.accepted = true;
                }

                Rectangle {
                    id: dim
                    anchors.fill: parent
                    radius: root.cornerRadius
                    color: Config.withAlpha(root.appearance.windowStyle.background ?? root.appearance.palette.background ?? Theme.background, 0.5)
                    opacity: Launcher.alertModel.visible ? 1 : 0

                    Behavior on opacity {
                        NumberAnimation {
                            duration: 150
                            easing.type: Easing.OutCubic
                        }
                    }
                }
            }

            AlertDialog {
                id: alertDialog
                appearanceOverrides: root.appearance.popupOverrides
            }

            MouseArea {
                anchors.fill: parent
                z: 300
                enabled: Launcher.canPositionWindow
                acceptedButtons: Qt.LeftButton
                readonly property int topGrabHeight: 12
                onPressed: mouse => {
                    if ((mouse.modifiers & root.dragModifier) || mouse.y < topGrabHeight) {
                        Launcher.beginWindowDrag();
                    } else {
                        mouse.accepted = false;
                    }
                }
                onPositionChanged: Launcher.updateWindowDrag()
                onReleased: Launcher.endWindowDrag()
                onCanceled: Launcher.endWindowDrag()
            }
        }
    }

    SaveFileFallback {}

    Window {
        id: anchorOverlay
        visible: Launcher.dragOverlayVisible && !root.sceneDragGuides
        x: Launcher.dragOverlayGeometry.x
        y: Launcher.dragOverlayGeometry.y
        width: Launcher.dragOverlayGeometry.width
        height: Launcher.dragOverlayGeometry.height
        flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.WindowTransparentForInput | Qt.WindowDoesNotAcceptFocus
        color: "transparent"

        Component.onCompleted: Launcher.registerDragOverlay(anchorOverlay)

        DragGuides {
            anchors.fill: parent
        }
    }

    Connections {
        target: Launcher.alertModel
        function onVisibleChanged() {
            if (Launcher.alertModel.visible) {
                alertDialog.open();
            } else {
                if (alertDialog.visible)
                    alertDialog.close();
                searchBar.focusInput();
            }
        }
    }

    Component {
        id: pageComponent
        LauncherPage {
            headerInset: root.headerOverlap
        }
    }

    Connections {
        target: Launcher
        function onSearchVisibleChanged() {
            if (!Launcher.searchVisible)
                Qt.callLater(searchBar.focusInput);
        }
        function onCommandViewPushed(componentUrl, properties) {
            commandStack.push(pageComponent, {
                viewUrl: componentUrl,
                viewProperties: properties
            }, StackView.Immediate);
        }
        function onCommandViewReplaced(componentUrl, properties) {
            commandStack.replace(commandStack.currentItem, pageComponent, {
                viewUrl: componentUrl,
                viewProperties: properties
            }, StackView.Immediate);
        }
        function onCommandViewPopped() {
            if (commandStack.depth > 1)
                commandStack.pop(StackView.Immediate);
        }
        function onOverlayChanged() {
            if (Launcher.hasOverlay) {
                overlayLoader.setSource(Launcher.overlayUrl, {
                    host: Launcher.overlayHost
                });
            } else {
                overlayLoader.source = "";
                searchBar.focusInput();
            }
        }
    }

    Connections {
        target: Launcher.nav
        function onWindowVisiblityChanged(visible) {
            if (visible) {
                root.aboutToShow();
                if (root.autoPlaceOnShow)
                    Launcher.prepareShow();
                root.visible = true;
                root.raise();
                root.requestActivate();
                searchBar.focusInput();
                if (entrance.duration > 0)
                    entrance.restart();
                root.shown();
            } else {
                root.visible = false;
                entrance.stop();
                frame.opacity = 1;
            }
        }
    }

    Shortcut {
        sequence: "Escape"
        enabled: !Launcher.alertModel.visible && !Launcher.actionPanel.open && !Launcher.footerPanel.open && !Launcher.hasOverlay
        onActivated: Launcher.handleEscape()
    }

    Shortcut {
        sequence: "Shift+Escape"
        enabled: !Launcher.alertModel.visible
        onActivated: Launcher.popToRoot()
    }

    Shortcut {
        sequence: Keybinds.toggleActionPanelSequence
        enabled: !Launcher.alertModel.visible
        onActivated: {
            if (Launcher.compacted)
                Launcher.expand();
            Launcher.actionPanel.toggle();
        }
    }

    onWidthChanged: {
        if (Launcher.canPositionWindow && root.autoPlaceOnShow && !root.hasThemeGeometry)
            root.x = Screen.virtualX + (Screen.width - root.width) / 2;
    }
    // platforms that shrink the window when compacted must keep the search bar in place
    onExpandedHeightChanged: {
        if (Launcher.canPositionWindow && root.autoPlaceOnShow && !root.hasThemeGeometry)
            root.y = Screen.virtualY + (Screen.height - root.expandedHeight) / 3;
    }

    onLauncherContentSizeChanged: if (visible && hasThemeGeometry)
        Qt.callLater(Launcher.prepareShow)

    Component.onCompleted: {
        if (Launcher.canPositionWindow && root.autoPlaceOnShow) {
            root.x = Screen.virtualX + (Screen.width - root.width) / 2;
            root.y = Screen.virtualY + (Screen.height - root.expandedHeight) / 3;
            Launcher.positionOnCursorScreen();
        }
    }
}
