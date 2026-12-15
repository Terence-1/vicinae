import QtQuick.Layouts
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
            geometry: {
                width: 700,
                height: 416
            },
            palette: {
                background: "#222d2c",
                foreground: "#edf8ed",
                muted: "#bed3bf",
                selection: "#4e795a",
                selectedText: "#ffffff"
            },
            window: {
                borderWidth: 0,
                radius: 12,
                paddingLeft: 12,
                paddingRight: 12
            },
            search: {
                background: "#304636"
            },
            results: {
                flow: "grid",
                columns: 5,
                cellHeight: 68,
                spacing: 6,
                radius: 10,
                iconsOnly: true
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
    }
}
