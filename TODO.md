# Make Vicinae’s QML theming as flexible as Rofi’s

## Goal and boundaries

Give themes Rofi-level control over launcher **layout and appearance** through the public QML API. The same Vicinae binary should support a conventional vertical launcher, bottom search, a single-row dmenu layout, and an application grid. Authors can arrange live controls, choose how results flow, and style the window and its contents.

- **Themes own presentation:** layout, decoration, sizing, placement where supported, typography, visual states, and optional regions.
- **Vicinae owns behavior:** search, ranking, selection, keyboard navigation, focus, accessibility, actions, extensions, and platform integration. Theme layouts arrange and style the existing controls.
- **Public contract:** use `Vicinae.Ui` and standard QtQuick. The internal `Vicinae` module is outside the supported API. Support for `.rasi` files and redesign of extension-specific views are outside the initial scope.

## 0. Consolidate the architecture

- [x] Start implementation from stock `main` at `a542bfe02`. The five unpushed prototype commits are preserved on the local `theming-prototype` branch.
- [x] Audit the prototype. Carry forward its file watcher, staged validation, last-good rollback, and opt-in recovery. Replace the per-slot engine bridge with a shared layout boundary. The Qt probe reproduced the foreign `QJSValue` rejection behind the shortcut-token warnings and verified that plain `QVariant` data transfers correctly.
- [x] Define and probe the layout contract below. Moving the same input between two theme trees preserved its text, focus, host engine, and ownership after the old tree was destroyed.
- [x] Capture the [stock appearance](build/screenshots/vicinae-theme-phase-0/default.png) and [Minimal Plum](build/screenshots/vicinae-theme-phase-0/minimal-plum.png) on the local KDE Wayland VM, using the prototype binary with customization disabled and enabled respectively.

**Exit gate:** The layout contract and what carries over from the prototype are explicit. Individual cosmetic slots can wait until that contract is proven.

### Layout contract

- The existing `ui/launcher.qml` path opts into a `Vicinae.Ui` **`LauncherTheme { apiVersion: 2 }`**. Its `layout` component creates one QtQuick item tree. The unpublished `LauncherUi` v1 prototype stays on the archive branch; reject unsupported versions with a diagnostic and migrate the reference examples to v2.
- An immutable `LauncherRegion` role marks each mount point: exactly one `Search`, exactly one `Results`, and zero or one `Footer`. Standard QtQuick anchors and layouts size and place them. A missing required region, duplicate role, or invalid root rejects the candidate. Phase 1 supports a fixed set of marker instances per theme load; layout bindings may move or resize them.
- Themes own the layout tree; Vicinae owns the live controls. Change their **visual parents** to fit the markers, leave QObject ownership and QML contexts with Vicinae, and restore focus after remount. Keep native popups and overlays in the launcher. Keep the native layout for compact mode and command-specific views initially.
- Create and validate a new layout off-screen before replacing the current one. On failure keep the last good layout. Deleting the file or disabling custom UI restores stock. Tear down the previous theme only after unmounting the live controls. Expose typed presentation data rather than sharing engine-owned JS objects.

## 1. Make the launcher layout composable

- [x] Keep a built-in arrangement for the live search/header, command viewport, and optional footer in `src/server/src/ui/qml/launcher/LauncherWindow.qml`.
- [x] Let theme QML arrange those live regions with standard QtQuick layouts and place decorative content around them. Keep popups, overlays, window input regions, and native chrome under the launcher’s control.
- [x] Preserve the live query and focus through hot reload; keep stock layouts for compact mode and command-specific views. Verified keyboard selection, command activation, actions without a footer, and uninterrupted [typing across compact expansion](build/screenshots/vicinae-theme-phase-1/compact-expanded.png).

**Exit gate passed:** One [GitHub-built binary](https://github.com/Terence-1/vicinae/actions/runs/49494156401) loaded [search above](build/screenshots/vicinae-theme-phase-1/search-top.png), [below](build/screenshots/vicinae-theme-phase-1/search-bottom.png), and [beside](build/screenshots/vicinae-theme-phase-1/search-side.png) the results in `ricing-vm`. A duplicate region kept the last good layout, and deleting the file restored stock.

## 2. Unify styling and inheritance

- [x] Define shared palette and typography, with overrides grouped by window, search, results, footer, and popup. Resolve styles in this order: **component override → shared theme style → platform and built-in defaults**.
- [x] Support backgrounds (including images and gradients), dimensions, spacing, per-side insets, borders and outlines, and normal/selected/hovered styles.
- [x] Share launcher styles with popups and allow an independent outline. Native popup materials remain in use where supported.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49496639713) passed. The VM demonstrated a [borderless launcher with an outlined panel](build/screenshots/vicinae-theme-phase-2/independent-outline.png), [live palette changes](build/screenshots/vicinae-theme-phase-2/live-reload.png), and an [image background](build/screenshots/vicinae-theme-phase-2/image-background.png).

## 3. Complete result presentation

- [x] Expose full standard-row visuals: icon position/size/visibility, title, subtitle, badges, and accessories. Keep the built-in interaction and accessibility wrapper.
- [x] Add section-header, empty-state, and loading-state components with read-only presentation data. Section headings can be hidden without removing them from the navigation model.
- [x] Add result spacing and scrollbar visibility to the standard list.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49497554338) passed, including transfer of shortcut tokens between QML engines. The VM showed [right-aligned native icons and custom headings](build/screenshots/vicinae-theme-phase-3/result-row-and-heading.png), [keyboard selection](build/screenshots/vicinae-theme-phase-3/keyboard-selection.png), and a [custom empty state](build/screenshots/vicinae-theme-phase-3/custom-empty.png).

## 4. Add result flows

- [x] Implement horizontal results with layout-aware navigation and scrolling. Combine the viewport with a side-by-side layout for a single-row dmenu launcher.
- [x] Add multi-column grids with configurable columns, cell dimensions, icon-only cells, and scrolling. Horizontal results support a configurable visible count. Both flows traverse the existing result model without inserting section headers as cells.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49500069557) passed. The VM showed a [single-row dmenu layout](build/screenshots/vicinae-theme-phase-4/dmenu.png) that [scrolls as selection advances](build/screenshots/vicinae-theme-phase-4/dmenu-scrolled.png), and a [multi-column grid](build/screenshots/vicinae-theme-phase-4/grid-arrows.png) with layout-aware arrow navigation.

## 5. Add desktop geometry and motion controls

- [x] Add fixed, percentage, and content-driven dimensions with optional bounds, monitor selection where supported, anchors, and offsets. Defaults come from existing settings, and the README documents platform limits.
- [x] Expose background opacity, native blur, layer-shell shadow, and entrance fade controls.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49502042496) passed. The VM showed a [bounded content-sized top bar](build/screenshots/vicinae-theme-phase-5/top-content-sized.png), [live placement and translucency changes](build/screenshots/vicinae-theme-phase-5/bottom-right-translucent.png), and the same top-bar dimensions on [regular Wayland](build/screenshots/vicinae-theme-phase-5/regular-wayland.png).

## 6. Ship theme authoring and management

- [x] Add named theme directories, metadata, previews, and a selector. Provide reload diagnostics with file and line information where available, last-good recovery, and safe mode. Document that QML themes execute code.
- [x] Document the public API and ship **Default Vicinae**, **Minimal Plum** (clock-only footer), **Rofi Classic** (compact vertical), **Dmenu** (single-row), and **Application Grid**. All five work on the same binary without private imports.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49505281918) passed. The VM captured the [selector and preview](build/screenshots/vicinae-theme-phase-6/selector.png), the [clock-only footer](build/screenshots/vicinae-theme-phase-6/minimal-plum.png), [Dmenu](build/screenshots/vicinae-theme-phase-6/dmenu.png), and the [Application Grid](build/screenshots/vicinae-theme-phase-6/application-grid.png). An invalid [named theme edit](build/screenshots/vicinae-theme-phase-6/reload-diagnostic.png) kept the last good theme, and [safe mode](build/screenshots/vicinae-theme-phase-6/safe-mode.png) used stock.

## 7. Extend beyond launcher parity

- [x] Extend the shared palette, styles, and visual slots to extension lists and grids, the emoji grid, Clipboard History’s list and preview, forms, and detail panels. Keep the native controls and selection behavior.

**Verified:** [Linux build, lint, and tests](https://github.com/Terence-1/vicinae/actions/runs/49506515844) passed. The VM showed [keyboard selection and the matching detail panel](build/screenshots/vicinae-theme-phase-7/extension-list-selection.png), [extension](build/screenshots/vicinae-theme-phase-7/extension-grid.png) and [emoji grids](build/screenshots/vicinae-theme-phase-7/emoji-grid.png), and a [styled Clipboard History preview](build/screenshots/vicinae-theme-phase-7/clipboard-preview.png). Typing continued in the [same form field across live reload](build/screenshots/vicinae-theme-phase-7/extension-form-reload.png), and [disabling the theme restored the stock form](build/screenshots/vicinae-theme-phase-7/extension-form-stock.png).

## Prototype reference

The five unpushed theming commits are on `theming-prototype`, above baseline `a542bfe02`. Use that branch as a reference when deciding what to bring into the new implementation.

| Commit | Feature |
| --- | --- |
| `0c9474002` | Hot-reloadable QML customization and result-row content |
| `95ddb53e8` | Search-bar decoration |
| `f8cf82607` | Footer and window appearance |
| `704c902b7` | Custom footer content and footer actions |
| `80fd34534` | Action-panel and footer-menu style inheritance |

- On `theming-prototype`, the `README.md` section “Custom launcher QML” and `src/server/src/ui/customization/launcher-ui-loader.cpp` describe the entry point, reload, validation, and recovery. `src/server/src/ui/customization/launcher-ui.hpp` defines its API.
- Reference captures: `build/screenshots/vicinae-custom-footer/centered-clock.png` and `build/screenshots/vicinae-action-panel/`. Before the restart discussion, the dev build, QML lint, and all 15 focused launcher UI tests passed. The local KDE Wayland VM verified popup styling, live reload, fallback, filtering, action execution, and opening actions without a footer.

## Build and verify

- Deliver one scoped feature at a time. Build locally with `make dev-build` to avoid replacing the running launcher; `make dev` also starts the dev server with `--replace --open`.
- Run `make qmllint` and `make format` for implementation changes. The prototype’s focused tests in `src/server/tests/launcher-ui.cpp` are a reference for the new suite.
- Test inside the local `ricing-vm`: stock and custom themes, partial overrides, valid/invalid live reload, focus, navigation, and relevant platform behavior. Use both regular and layer-shell windows on Linux when testing placement. Validate macOS and Windows native behavior when available.
- Capture and show screenshots, then record the verified phase with a Conventional Commit and update the checklist. If a GitHub build is needed before VM verification, commit the build snapshot with the same message convention and push it to a dedicated build branch on the fork. Keep `main`, runtime data, external configs, and screenshots out of those build pushes.
