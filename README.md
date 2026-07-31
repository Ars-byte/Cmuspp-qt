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

- **Qt 5.15** — Core, Gui, Widgets, Multimedia (+ Wayland plugin recommended)
- **qmake** (included in Qt5 dev packages)
- **C++17** compiler (gcc ≥ 9 / clang ≥ 10)
- **make**
- **GStreamer** runtime plugins (for Qt Multimedia audio decoding — mp3/flac/ogg)

### Install build dependencies per distro

**Void Linux** (xbps):
```bash
sudo xbps-install -Sy base-devel qt5-devel qt5-multimedia-devel qt5-wayland-devel pkg-config
```
Reproductor en runtime:
```bash
sudo xbps-install -Sy qt5 qt5-multimedia qt5-wayland gst-plugins-good gst-plugins-ugly gst-libav
```

**Debian / Ubuntu / Mint** (apt):
```bash
sudo apt-get update
sudo apt-get install -y build-essential \
    qt5-qmake qtbase5-dev qtmultimedia5-dev \
    libqt5multimedia5-plugins qt5-wayland pkg-config
```
Reproductor en runtime:
```bash
sudo apt-get install -y libqt5core5a libqt5gui5 libqt5widgets5 libqt5multimedia5 \
    qt5-wayland gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
    gstreamer1.0-plugins-ugly gstreamer1.0-libav
```

**Fedora** (dnf):
```bash
sudo dnf install --refresh gcc-c++ make qt5-qtbase-devel qt5-qtmultimedia-devel \
    qt5-qtwayland-devel pkgconf-pkg-config
```
Reproductor en runtime:
```bash
sudo dnf install qt5-qtbase qt5-qtmultimedia qt5-qtwayland \
    gstreamer1-plugins-good gstreamer1-plugins-bad-free gstreamer1-plugins-ugly-free \
    gstreamer1-libav
```

**NixOS** (nix):
```bash
# Modo shell (sin tocar tu sistema):
nix-shell shell.nix --run 'qmake cmuspp-qt.pro && make'

# O declarativo en configuration.nix:
# environment.systemPackages = with pkgs; [ qt5.qmake qt5.qtbase qt5.qtmultimedia ];
```

### Quick start (scripts)

El repo incluye tres scripts en `scripts/`:

```bash
git clone https://github.com/Ars-byte/Cmuspp-qt.git
cd Cmuspp-qt

./scripts/install-deps.sh        # instala deps de build + runtime (Void/Debian/Fedora)
./scripts/build.sh               # compila build/cmuspp-qt (release, stripped)
./scripts/package.sh             # genera .xbps + .deb + .AppImage en dist/
```

### Build from source (manual)

```bash
qmake cmuspp-qt.pro
make -j"$(nproc)"
./build/cmuspp-qt
```

### Install to the system

```bash
sudo make install PREFIX=/usr     # /usr/bin/cmuspp-qt + themes + .desktop + icono
# o a un staging:
make install INSTALL_ROOT="$PWD/pkg" PREFIX=/usr
```

### Run

```bash
./build/cmuspp-qt
```

On Wayland, the player automatically detects the platform. If `qt5-wayland` is not installed, it falls back to xcb.

## Packaging

`scripts/package.sh` genera los tres formatos desde tu máquina (después de `build.sh`):

```bash
./scripts/package.sh              # xbps + deb + appimage
./scripts/package.sh xbps        # solo .xbps (Void)
./scripts/package.sh deb         # solo .deb
./scripts/package.sh appimage    # solo .AppImage
```

Los artefactos caen en `dist/`:

| Archivo | Distribución | Instalación |
|---------|--------------|-------------|
| `cmuspp-qt-<ver>_1.x86_64.xbps` | Void Linux | `sudo xbps-install ./dist/cmuspp-qt-*.x86_64.xbps` |
| `cmuspp-qt_<ver>_amd64.deb`     | Debian / Ubuntu / Mint | `sudo apt install ./dist/cmuspp-qt_*_amd64.deb` |
| `cmuspp-qt-<ver>-x86_64.AppImage` | Portable | `chmod +x ./dist/cmuspp-qt-*.AppImage && ./dist/cmuspp-qt-*.AppImage` |

> **AppImage runtime deps**: GStreamer plugins del sistema (no se bundleean):
> ```bash
> # Debian/Ubuntu
> sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-ugly gstreamer1.0-libav
> # Void
> sudo xbps-install gst-plugins-good1 gst-plugins-ugly1 gst-libav1
> # Fedora
> sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-ugly-free gstreamer1-libav
> ```

Para subir a GitHub Releases, adjunta manualmente los archivos de `dist/` (la API de releases acepta `.deb`, `.xbps` y `.AppImage` como assets binarios).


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
