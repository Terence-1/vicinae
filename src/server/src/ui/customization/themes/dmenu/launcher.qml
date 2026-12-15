import QtQuick
import QtQuick.Layouts
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
            geometry: {
                width: "100%",
                height: 42,
                anchor: "top"
            },
            palette: {
                background: "#19283a",
                foreground: "#f0f6ff",
                muted: "#bad2eb",
                selection: "#426d99",
                selectedText: "#ffffff"
            },
            window: {
                borderWidth: 0,
                radius: 0,
                shadow: false
            },
            search: {
                height: 42,
                background: "#243e56",
                paddingLeft: 12
            },
            results: {
                flow: "horizontal",
                visibleCount: 5,
                cellHeight: 40,
                inset: 2,
                radius: 0
            }
        })
    resultContent: LauncherVisual {
        id: result
        Text {
            anchors.fill: parent
            anchors.leftMargin: 10
            anchors.rightMargin: 10
            text: result.presentation.title
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
            color: result.presentation.foreground
            font.pointSize: result.presentation.fontSize
        }
    }
    layout: RowLayout {
        spacing: 4
        LauncherRegion {
            role: LauncherRegion.Search
            Layout.preferredWidth: 200
            Layout.fillHeight: true
        }
        LauncherRegion {
            role: LauncherRegion.Results
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }
}
