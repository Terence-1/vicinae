pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    property alias source: image.source
    property alias cache: image.cache

    LauncherViewDecoration {
        id: decoration
        anchors.fill: parent
        slotName: "previewBackground"
        surfaceColor: appearance?.previewStyle.background ?? "transparent"
        values: ({
                kind: "image"
            })
    }

    ViciImage {
        id: image
        anchors.fill: parent
        anchors.margins: decoration.appearance?.previewStyle.padding ?? 10
        fillMode: Image.PreserveAspectFit
        sourceSize: Qt.size(width, height)
    }
}
