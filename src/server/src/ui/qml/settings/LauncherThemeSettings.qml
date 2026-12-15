pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

SettingsGroup {
    id: root
    required property LauncherThemeSettingsModel model

    SettingsRow {
        label: qsTr("Launcher layout")
        description: root.model.safeMode ? qsTr("Safe mode is active. Custom launcher QML is disabled.") : qsTr("Select a layout or load a local QML theme. QML themes execute code; use only themes you trust.")
        showSeparator: true

        SearchableDropdown {
            width: parent.width
            model: root.model.options
            currentItem: root.model.current
            placeholder: qsTr("Select a launcher layout")
            readOnly: root.model.safeMode
            onActivated: item => root.model.select(item.id)
        }
    }

    SettingsRow {
        label: qsTr("Preview")
        description: root.model.current.description ?? ""
        visible: preview.status === Image.Ready

        Item {
            width: parent.width
            implicitHeight: 104

            Image {
                id: preview
                anchors.fill: parent
                source: root.model.current.preview ?? ""
                sourceSize.width: 400
                fillMode: Image.PreserveAspectFit
                asynchronous: true
                Accessible.ignored: true
            }
        }
    }

    SettingsRow {
        label: qsTr("Theme diagnostics")
        description: root.model.diagnostic || qsTr("Reload the current layout and discover new local themes.")
        showSeparator: false

        ViciButton {
            width: parent.width
            text: qsTr("Reload")
            onClicked: root.model.reload()
        }
    }
}
