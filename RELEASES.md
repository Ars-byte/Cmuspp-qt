# Releases

All notable releases of **CMUS++ Qt Edition**.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [1.0.3] — 2026-07

### Added
- **Manual shuffle and loop modes** that actually work (Off → List → Track loop cycle).
- **82 themes** ported from terminal CMUS++ — Catppuccin, Gruvbox, Solarized, Tokyo-Night, Nord, Rose-Pine, Horizon, and more.
- **Theme parser** `src/core/themeparser.{h,cpp}` translating the original XML format to Qt stylesheets.
- **Persistent theme selection** via QSettings (restored on next launch).
- **`About` button** in the control bar (replaces the Help menu).
- Keyboard shortcuts: `L` (loop), `S` (shuffle), `T` (themes).
- **GitHub Actions workflow** (`.github/workflows/build-and-release.yml`) that builds Linux / Windows / macOS binaries on a `v*` tag push and publishes a Release with the assets attached.
- **Auto platform fallback** to `xcb` when `QT_QPA_PLATFORM=wayland` is set but `qt5-wayland` is not installed.
- CLI option `--help`, `--version`, `-d / --dir`.
- Modular project layout (`src/ui`, `src/dialogs`, `src/core`).
- MIT License.

### Changed
- UI now text-only and minimal (no emojis/unicode glyphs).
- Cover widget no longer paints a card border or shadow → eliminates the white halos around album covers.
- Seek bar shows current/total time on opposite sides instead of `MM:SS / MM:SS`.
- More responsive window resize: minimum dropped from 900×540 → 420×280; volume slider no longer fixed width.
- Memory optimizations: `-Os`, `--as-needed`, `--gc-sections`, downscale covers to 512 px max, timer bumped from 250 ms → 500 ms.

### Removed
- `Help` top menu — replaced with the `About` button in the control bar.
- `multimediawidgets` dependency (no `QVideoWidget` was being used).
- All emoji/unicode glyphs from buttons and menus.

---

## [1.0.2] — 2026-07

### Added
- `qputenv`-based platform plugin bootstrap to avoid the Wayland-plugin-missing crash on Void Linux + Sway.
- Status bar for transient error messages.

### Changed
- Cover art loads from `ID3 APIC` metadata first, then falls back to folder images.
- Bumped version metadata.

---

## [1.0.1] — 2026-04

### Added
- Initial Qt5 GUI port of the terminal CMUS++ player.
- Cover art display, playlist with live filter, theme selector, about dialog.
- Keyboard shortcuts: Space, N/P, arrows, O for open.
