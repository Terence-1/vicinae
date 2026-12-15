import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
            geometry: {
                width: 550,
                height: 340
            },
            palette: {
                background: "#20232b",
                foreground: "#e7eaf0",
                muted: "#a8b4c6",
                selection: "#3c5876",
                selectedText: "#ffffff"
            },
            window: {
                radius: 0,
                borderWidth: 1,
                borderColor: "#52677e"
            },
            search: {
                height: 36,
                background: "#2b3442"
            },
            results: {
                height: 30,
                radius: 0,
                inset: 0,
                sectionsVisible: false
            }
        })
}
