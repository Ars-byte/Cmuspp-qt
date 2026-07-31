# Cmuspp-qt

Minimal Qt5 music player with 82 XML themes, loop/shuffle, and cover art.

**Founded March 2026 by [Ars-byte](https://github.com/Ars-byte)**

![Linux](https://img.shields.io/badge/platform-linux-lightgrey)
![Qt5](https://img.shields.io/badge/Qt-5.15-green)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-brightgreen)

---

## Features

- **Minimalist UI** — pure Qt5 Widgets, no bloat, no icons, no toolbars
- **82 XML themes** — Catppuccin, Tokyo Night, Gruvbox, Nord, Rose Pine, Everforest, Kanagawa, Solarized, and many more. Live switching without restart.
- **Manual loop/shuffle** — Off / List / Track loop modes, toggle shuffle. No reliance on buggy QMediaPlaylist.
- **Cover art** — embedded album art display, no white borders, no shadow cards
- **Lightweight** — ~38 MB private memory, 164 KB stripped binary
- **Native Wayland** — auto-detects Wayland, falls back to xcb if Qt5 Wayland not available

## Screenshots

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/4b13daac-fbf8-413d-9cd8-704ccdc43f4f" />


## Build

### Dependencies

- Qt 5.15 (Widgets, Multimedia)
- qmake (part of Qt5)
- C++17 compiler (gcc / clang)
- make

### Build from source

```bash
git clone https://github.com/Ars-byte/Cmuspp-qt.git
cd Cmuspp-qt
qmake cmuspp-qt.pro
make
```

### Run

```bash
./cmuspp-qt
```

On Wayland, the player automatically detects the platform. If `qt5-wayland` is not installed, it falls back to xcb.

## Usage

### Keyboard shortcuts

| Key       | Action          |
|-----------|-----------------|
| `Space`   | Play / Pause    |
| `Left`    | Previous track  |
| `Right`   | Next track      |
| `Up`      | Volume up       |
| `Down`    | Volume down     |
| `M`       | Mute toggle     |
| `Delete`  | Remove from playlist |
| `Return`  | Play selected track |
| `T`       | Toggle theme selector |

### Controls

- **Playlist** pane — double-click or press Enter to play
- **Loop** button cycles: Off → List → Track → Off
- **Shuffle** toggles random playback order
- **Volume** slider (responsive 60–120 px)
- **About** button — credits and version info

## Themes

82 hand-picked XML themes in the `themes/` directory. Switch live via the theme selector dialog (`T` key or theme button).

Full list: [Themes Index](RELEASES.md#themes)

| Category | Themes |
|----------|--------|
| **Catppuccin** | frappe, macchiato, mocha (blue, lavender, mauve, pink, rosewater, sapphire) |
| **Tokyo Night** | storm, moon |
| **Gruvbox** | gruvbox-material, gruvboxalt |
| **Nord** | nord-aurora |
| **Rose Pine** | rose-pine, rose-pine-moon, rose-pine-moon-alt, rose-pine-alt |
| **Everforest** | everforest, everforest-alt, everforest-material |
| **Kanagawa** | dragon, kasumi, paper |
| **Solarized** | solarized, solarized-osaka |
| **And more** | adw, atuel, ayu-*, breeze, cherry-blossom, cyberpunk, flexoki, github-dark, horizon, monokai, oxocarbon, zenbones, etc. |

## License

[MIT](LICENSE) — free to use, modify, and distribute.
