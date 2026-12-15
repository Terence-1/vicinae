import QtQuick
import QtQuick.Layouts
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
            palette: {
                background: "#281e2e",
                foreground: "#faeefe",
                muted: "#d1a8d5",
                selection: "#573b63",
                selectedText: "#ffffff"
            },
            window: {
                borderWidth: 0,
                radius: 14,
                paddingLeft: 12,
                paddingRight: 12
            },
            search: {
                height: 54
            },
            popup: {
                borderWidth: 1,
                borderColor: "#9872a7"
            }
        })
    layout: ColumnLayout {
        LauncherRegion {
            role: LauncherRegion.Search
            Layout.fillWidth: true
        }
        LauncherRegion {
            role: LauncherRegion.Results
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
        Text {
            id: clock
            Layout.fillWidth: true
            Layout.preferredHeight: 34
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: "#e9c9ee"
            text: Qt.formatTime(new Date(), Qt.locale().timeFormat(Locale.ShortFormat))

            Timer {
                interval: 1000
                repeat: true
                running: clock.Window.window?.visible ?? false
                onTriggered: clock.text = Qt.formatTime(new Date(), Qt.locale().timeFormat(Locale.ShortFormat))
            }
        }
    }
}
