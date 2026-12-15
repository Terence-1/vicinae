<div>
  <p align="center">
    <img
      width="96"
      src="extra/vicinae.png"
      alt="Vicinae text logo"
    />
  </p>
  
  <h1 align="center"><b>Vicinae</b></h1>
  <h4 align="center">A focused launcher for your desktop</h4>
  
  <p align="center">
     <a href="https://vicinae.com"><img src="https://img.shields.io/badge/website-vicinae.com-black.svg" alt="Website"></a>
    <a href="https://discord.gg/rP4ecD42p7"><img src="https://img.shields.io/badge/Discord-Join-5865F2?logo=discord&logoColor=white" alt="Discord"></a>
  </p>
  <img alt="Vicinae screenshot" src="extra/screenshot.png" />
</div>


**Vicinae** (pronounced _"vee-CHEE-nay"_) is a high-performance, native command palette for your desktop.

Out of the box, Vicinae can be your:

- [Dictation](https://docs.vicinae.com/dictation)
- [AI chat](https://docs.vicinae.com/ai)
- app search
- [clipboard history](https://docs.vicinae.com/clipboard)
- [text expander (snippets)](https://docs.vicinae.com/snippets)
- [file search](https://docs.vicinae.com/file-search)
- [browser tab switcher](https://docs.vicinae.com/browser-extension)
- [emoji picker](https://docs.vicinae.com/emoji)
- [calculator](https://docs.vicinae.com/calculator)
- [window/workspace switcher](https://docs.vicinae.com/window)
- font browser
- volume controller

When you need more, Vicinae can be extended in several ways:

- [React/Typescript extensions](https://docs.vicinae.com/extensions/introduction), compatible with the Raycast ecosystem. In-app integration with the [Vicinae store](https://www.vicinae.com/extensions) and the [Raycast store](https://www.raycast.com/store).
- [Script commands](https://docs.vicinae.com/scripts/getting-started), also compatible with the Raycast feature of the same name, with special Vicinae additions.
- [dmenu style menu creation](https://docs.vicinae.com/dmenu), the linux minimalist way!

## Documentation

Everything you need to know to get started with Vicinae is at [vicinae.com](https://vicinae.com). If you have any question, please feel free to come ask it on [discord](https://discord.gg/rP4ecD42p7)!

### Custom launcher layouts

Choose **Settings → Appearance → Launcher layout** to select Default Vicinae, Minimal Plum, Rofi Classic, Dmenu, Application Grid, or a local theme. The selector shows a preview and reports reload errors. **Reload** also refreshes the list of theme directories. QML themes execute code with Vicinae's privileges; use only themes you trust.

To install a named theme, create `ui/themes/<id>/launcher.qml` inside the Vicinae configuration directory. Add `metadata.json` next to it with optional `name`, `description`, and `preview` fields. The preview is an image filename in the same directory. Choose it in Settings, or set `launcher_window.custom_ui` to `true` and `launcher_window.custom_theme` to `"user:<id>"`. The reference themes use `builtin:minimal-plum`, `builtin:rofi-classic`, `builtin:dmenu`, and `builtin:application-grid`.

The `"local"` selection loads `ui/launcher.qml` directly, using the same opt-in setting. Edits reload automatically. An invalid edit leaves the last valid layout active and reports the source location when QML supplies one. To restore the stock layout, remove the selected file, choose Default Vicinae, or set `launcher_window.custom_ui` to `false`. Restart with `VICINAE_DISABLE_CUSTOM_UI=1` to bypass all custom themes in safe mode.

This example puts search below the results and omits the footer:

```qml
import QtQuick
import QtQuick.Layouts
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    layout: ColumnLayout {
        LauncherRegion {
            role: LauncherRegion.Results
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
        LauncherRegion {
            role: LauncherRegion.Search
            Layout.fillWidth: true
        }
    }
}
```

Every custom layout needs one `Search` region and one `Results` region. Add at most one `Footer` region to show the launcher footer. These regions arrange the existing controls, so typing, result navigation, and shortcuts still work. Compact mode and command views use the built-in layout.

#### Style the launcher and popups

Set `style` to a map of appearance groups. Leave `layout` unset to keep the default arrangement:

```qml
import QtQuick
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
        palette: {
            background: "#21182c",
            foreground: "#f4edf9",
            muted: "#c2b4d0",
            selection: "#573d72"
        },
        typography: { family: "sans-serif", pointSize: 11 },
        window: { borderWidth: 0, radius: 0, paddingTop: 8 },
        search: { background: "#30233c", paddingLeft: 20 },
        results: { height: 36, radius: 5 },
        footer: { height: 34 },
        popup: { borderWidth: 2, borderColor: "#a47ac9", radius: 6 }
    })
    background: Rectangle {
        gradient: Gradient {
            GradientStop { position: 0; color: "#21182c" }
            GradientStop { position: 1; color: "#2c1c39" }
        }
    }
}
```

Component overrides take precedence over the shared palette and typography. The action panel, footer menu, and confirmation dialogs inherit the launcher’s surface and outline unless `popup` overrides them. The action panel and footer menu also inherit result highlights. Confirmation buttons retain their warning color. Native popup materials and system-drawn frames retain their platform styling. The optional `background` item fills the launcher behind its content; it can show a gradient or an `Image` and does not receive pointer input.

| Style group | Properties |
| --- | --- |
| `palette` | `background`, `foreground`, `muted`, `border`, `selection`, `selectedText`, `hover`, `hoveredText` |
| `typography` | `family`, `pointSize` |
| `window` | `background`, `borderColor`, `borderWidth`, `radius`, `paddingLeft`, `paddingTop`, `paddingRight`, `paddingBottom` |
| `search` | `background`, `foreground`, `placeholder`, `height`, `paddingLeft`, `paddingRight`, `fontFamily`, `fontSize` |
| `results` | `foreground`, `muted`, `selection`, `selectedText`, `hover`, `hoveredText`, `height`, `radius`, `inset`, `paddingLeft`, `paddingRight`, `fontFamily`, `fontSize` |
| `footer` | `background`, `foreground`, `height` |
| `popup` | `background`, `borderColor`, `borderWidth`, `radius`, `selection`, `hover` |

Dimensions use logical pixels and font sizes use points. Set dimensions on `LauncherRegion` when a specific custom layout needs different geometry.

#### Replace result visuals

Use `resultContent` to render a standard result row. Vicinae still handles selection, clicks, dragging, shortcuts, and accessibility. Add a `ResultIcon` where the built-in icon should appear, or omit it for a text-only row:

```qml
resultContent: LauncherVisual {
    id: visual

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        spacing: 8

        Text {
            Layout.fillWidth: true
            text: visual.presentation.title
            textFormat: Text.PlainText
            color: visual.presentation.foreground
            font.family: visual.presentation.fontFamily
            font.pointSize: visual.presentation.fontSize
            elide: Text.ElideRight
        }
        ResultIcon {
            visible: visual.presentation.hasIcon
        }
    }
}
```

The read-only `presentation` provides `title`, `subtitle`, `alias`, `hasIcon`, `shortcutTokens`, `accessories`, `selected`, `hovered`, `active`, `foreground`, `muted`, `fontFamily`, and `fontSize`. Shortcut tokens and accessories carry a `text` value. Calculator and color results keep their dedicated renderers.

The `sectionContent`, `emptyContent`, and `loadingContent` slots also take a `LauncherVisual`. Each receives `title`, `foreground`, `muted`, `fontFamily`, and `fontSize`; empty content also receives `description`. A command with its own empty view retains that view.

In `style.results`, set `spacing` between rows, `sectionHeight` for section headings, or `sectionsVisible: false` to hide them. `scrollbarVisible: false` hides the scrollbar without disabling scrolling.

#### Arrange results in a row or grid

Set `style.results.flow` to `"horizontal"` for a single scrolling row, `"grid"` for a multi-column grid, or `"vertical"` for the default list. Horizontal and grid flows apply to root search and show selectable results without inserting section heading cells. Action shortcuts and selection still refer to the original results.

In horizontal mode, Left/Right (or Up/Down) move one result. In a grid, Left/Right stay on the current row and Up/Down move between rows. The section shortcuts still jump to the next result group.

Use `visibleCount` or `cellWidth` to set the width of horizontal results; in grids, `columns` sets the number of columns and `cellWidth` can instead guide the automatic column count. `cellHeight`, `spacing`, and `iconsOnly` control cells in both layouts. A custom `resultContent` takes precedence over the built-in icon-only renderer.

For a dmenu-style window, use a `RowLayout` with `Search` and `Results` regions, select horizontal results, omit `Footer`, and set a short launcher height in `style.geometry.height`.

#### Size and position the launcher

`style.geometry.width` and `height` accept logical pixels, percentages such as `"80%"` of the monitor's work area, or `"content"`. Content sizing uses the layout root's `implicitWidth` or `implicitHeight` plus the window insets. If the layout has no positive implicit size on that axis, Vicinae uses `launcher_window.size`. Use `minWidth`, `maxWidth`, `minHeight`, and `maxHeight` for bounds. A command's explicit size override takes precedence.

For example, `geometry: { width: "80%", height: "content", maxWidth: 1100, anchor: "top", offsetY: 12 }` puts a bounded launcher 12 logical pixels below the work area's top edge. Anchor values are `top-left`, `top`, `top-right`, `left`, `center`, `right`, `bottom-left`, `bottom`, and `bottom-right`. `offsetX` and `offsetY` are signed offsets from the anchor. Without an explicit anchor, offsets are relative to the platform's default position. Specifying placement overrides the position saved by dragging. `monitor` can be `"pointer"`, `"primary"`, or a Qt screen name; unknown names fall back to the default output.

On Linux with layer shell, the compositor chooses the output; anchors and offsets place the launcher within that output. Regular Wayland windows cannot choose their own output or absolute position. On Windows and macOS, Vicinae uses the native window and its available screen geometry.

`style.window.opacity` controls the background color's alpha without fading text. `blur` overrides the blur setting where native blur is available. `shadow: false` disables Vicinae's layer-shell shadow where supported; window-manager shadows are platform controlled. `showDuration` sets the optional entrance fade in milliseconds (0–500, default 0). It leaves input, focus, and native material handling with Vicinae.

#### Style command views

Standard extension lists share the result, section heading, empty, and loading slots. Clipboard History uses the result colors, typography, row height, and padding while keeping its native pin and tag indicators. Root-search placement and result flow do not change a command's layout.

| Style group | Fields |
| --- | --- |
| `grid` | `background`, `selection`, `hover`, `selectionBorder`, `hoverBorder`, `foreground`, `radius`, `spacing`, `padding`, `scrollbarVisible` |
| `form` | `background`, `foreground`, `muted`, `border`, `focusBorder`, `radius`, `spacing`, `padding` |
| `detail` | `background`, `foreground`, `muted`, `padding`, `spacing` |
| `preview` | `background`, `foreground`, `padding` |

The emoji and extension grids use `grid` for their native cells; `results` remains the style group for root search, including root's grid flow. These optional `LauncherVisual` components can decorate command views:

- `gridOverlay` draws over a native cell. It receives `title`, `subtitle`, `selected`, and `hovered`.
- `formLabel` replaces the visible field label. It receives `title`, `stacked`, and `invalid`; the native field retains the original accessible label.
- `detailBackground` draws behind a detail panel. It receives `hasContent` and `metadataCount`.
- `previewBackground` draws behind a file or clipboard preview. It receives `kind` (`"image"`, `"text"`, or `"unavailable"`).

Each component also receives `foreground`, `muted`, `fontFamily`, and `fontSize`. These slots do not receive form values, clipboard payloads, source URLs, or native view objects.

## Sponsors

### Gold sponsors

<table>
  <tbody>
    <tr>
      <td align="center" valign="middle">
        <a href="https://depot.dev/?utm_source=vicinae&utm_medium=readme" target="_blank">
          <picture>
            <source media="(prefers-color-scheme: light)" srcset="https://depot.dev/assets/brand/horizontal/v2/depot-logo-horizontal-on-light-x3.png" />
            <source media="(prefers-color-scheme: dark)" srcset="https://depot.dev/assets/brand/horizontal/v2/depot-logo-horizontal-on-dark-x3.png" />
            <img src="https://depot.dev/assets/brand/horizontal/v2/depot-logo-horizontal-on-light-x3.png" width="450" alt="Depot logo" />
          </picture>
        </a>
      </td>
    </tr>
  </tbody>
</table>

### Silver Sponsors

<table>
  <tbody>
    <tr>
      <td align="center" valign="middle">
        <a href="https://coderabbit.link/vicinaehq" target="_blank"><img src="https://avatars.githubusercontent.com/u/132028505?s=200&v=4" height="100" alt="CodeRabbit logo"></a>
      </td>
    </tr>
  </tbody>
</table>

### Supporter sponsors

<table>
  <tbody>
    <tr>
      <td align="center" valign="middle">
        <a href="https://github.com/jaredallard" target="_blank"><img src="https://avatars.githubusercontent.com/u/2391349?v=4" height="60" alt="Jared Allard's pp"></a>
      </td>
    </tr>
  </tbody>
</table>

---

[And all our other amazing sponsors!](https://github.com/sponsors/vicinaehq#sponsors)

## Acknowledgments

Special thanks to the [Soulver](https://soulver.app?utm_source=vicinae&utm_medium=readme) team for allowing us to ship SoulverCore as a calculator backend option on macOS.
