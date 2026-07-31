# Cmuspp-qt

<p align="center">
  <img src="cmuspp-qt.png" alt="CMUS++ Qt Logo" width="160" />
</p>

Minimalistischer Musik-Player mit Qt5, 82 XML-Themes, Loop/Shuffle und Cover-Art.

**Gegründet im März 2026 von [Ars-byte](https://github.com/Ars-byte)**

[English](README.md) · [Español](README.es.md) · [Deutsch](README.de.md)

![Linux](https://img.shields.io/badge/platform-linux-lightgrey)
![Qt5](https://img.shields.io/badge/Qt-5.15-green)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-brightgreen)
![Release](https://img.shields.io/badge/release-v1.0.4-blue)

---

## Funktionen

- **Minimalistische UI** — reines Qt5 Widgets, kein Ballast, keine Icons, keine Symbolleisten
- **82 XML-Themes** — Catppuccin, Tokyo Night, Gruvbox, Nord, Rose Pine, Everforest, Kanagawa, Solarized und viele mehr. Live-Umschaltung ohne Neustart.
- **Manuelles Loop/Shuffle** — Loop-Modi Off / Liste / Titel, umschaltbares Shuffle. Ohne das fehleranfällige QMediaPlaylist.
- **Cover-Art** — eingebettetes Album-Art wird angezeigt, ohne weiße Ränder, ohne Schattenkarten
- **Ressourcenschonend** — ~38 MB privater Speicher, 161 KB gestripptes Binary
- **Natives Wayland** — erkennt Wayland automatisch, fällt auf xcb zurück, falls Qt5-Wayland nicht verfügbar ist

## Screenshots

<img width="1920" height="1080" alt="Screenshot" src="https://github.com/user-attachments/assets/4b13daac-fbf8-413d-9cd8-704ccdc43f4f" />

## Installation (von Releases)

Lade das Paket für deine Distribution vom
[**Release v1.0.4**](https://github.com/Ars-byte/Cmuspp-qt/releases/tag/v1.0.4) herunter:

| Paket | Distribution | Installation |
|---------|--------------|-------------|
| `cmuspp-qt-1.0.4_1.x86_64.xbps` | Void Linux | siehe Befehle unten |
| `cmuspp-qt_1.0.4_amd64.deb` | Debian / Ubuntu / Mint | `sudo apt install ./cmuspp-qt_1.0.4_amd64.deb` |
| `cmuspp-qt-1.0.4-x86_64.AppImage` | Beliebig (portable) | `chmod +x cmuspp-qt-1.0.4-x86_64.AppImage && ./cmuspp-qt-1.0.4-x86_64.AppImage` |

Direkte Download-Links:
```
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt-1.0.4_1.x86_64.xbps
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt_1.0.4_amd64.deb
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt-1.0.4-x86_64.AppImage
```

**Void Linux** (erfordert Indexierung des lokalen Repositories mit `xbps-rindex`):
```bash
# lokales Repo-Verzeichnis anlegen und Paket + Index hinzufügen
mkdir -p ~/repo && cp cmuspp-qt-1.0.4_1.x86_64.xbps ~/repo/
xbps-rindex -a ~/repo/cmuspp-qt-1.0.4_1.x86_64.xbps
# aus dem lokalen Repository installieren (Runtime-Abhängigkeiten werden auch aus den System-Repos aufgelöst)
sudo xbps-install --repository=~/repo cmuspp-qt
```

> **AppImage-Runtime-Abhängigkeiten**: benötigt die GStreamer-Plugins des Systems (nicht gebündelt):
> ```bash
> # Debian/Ubuntu
> sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-ugly gstreamer1.0-libav
> # Void
> sudo xbps-install gst-plugins-good1 gst-plugins-ugly1 gst-libav
> # Fedora
> sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-ugly-free gstreamer1-libav
> ```

## Kompilieren

### Abhängigkeiten

- **Qt 5.15** — Core, Gui, Widgets, Multimedia (Wayland-Plugin empfohlen)
- **qmake** (in den Qt5-Entwicklungspaketen enthalten)
- **C++17**-Compiler (gcc ≥ 9 / clang ≥ 10)
- **make**
- **GStreamer**-Runtime-Plugins (für die Audio-Dekodierung von Qt Multimedia — mp3/flac/ogg)

### Build-Abhängigkeiten pro Distribution installieren

**Void Linux** (xbps):
```bash
sudo xbps-install -Sy base-devel qt5-devel qt5-multimedia-devel qt5-wayland-devel pkg-config
```
Runtime-Abhängigkeiten:
```bash
sudo xbps-install -Sy qt5 qt5-multimedia qt5-wayland gst-plugins-good1 gst-plugins-ugly1 gst-libav
```

**Debian / Ubuntu / Mint** (apt):
```bash
sudo apt-get update
sudo apt-get install -y build-essential \
    qt5-qmake qtbase5-dev qtmultimedia5-dev \
    libqt5multimedia5-plugins qt5-wayland pkg-config
```
Runtime-Abhängigkeiten:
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
Runtime-Abhängigkeiten:
```bash
sudo dnf install qt5-qtbase qt5-qtmultimedia qt5-qtwayland \
    gstreamer1-plugins-good gstreamer1-plugins-bad-free gstreamer1-plugins-ugly-free \
    gstreamer1-libav
```

**NixOS** (nix):
```bash
# Shell-Modus (ohne das System zu verändern):
nix-shell shell.nix --run 'qmake cmuspp-qt.pro && make'

# Oder deklarativ in der configuration.nix:
# environment.systemPackages = with pkgs; [ qt5.qmake qt5.qtbase qt5.qtmultimedia ];
```

### Schnellstart (Skripte)

Das Repo enthält drei Skripte in `scripts/`:

```bash
git clone https://github.com/Ars-byte/Cmuspp-qt.git
cd Cmuspp-qt

./scripts/install-deps.sh        # installiert Build- + Runtime-Abhängigkeiten (Void/Debian/Fedora)
./scripts/build.sh               # kompiliert build/cmuspp-qt (Release, gestrippt)
./scripts/package.sh             # erzeugt .xbps + .deb + .AppImage in dist/
```

### Aus dem Quellcode bauen (manuell)

```bash
qmake cmuspp-qt.pro
make -j"$(nproc)"
./build/cmuspp-qt
```

### Im System installieren

```bash
sudo make install PREFIX=/usr     # /usr/bin/cmuspp-qt + Themes + .desktop + Icon
# oder in ein Staging-Verzeichnis:
make install INSTALL_ROOT="$PWD/pkg" PREFIX=/usr
```

### Ausführen

```bash
./build/cmuspp-qt
```

Unter Wayland erkennt der Player die Plattform automatisch. Falls `qt5-wayland` nicht installiert ist, wird auf xcb zurückgegriffen.

## Verpacken

`scripts/package.sh` erzeugt die drei Formate auf deinem Rechner (nach `build.sh`):

```bash
./scripts/package.sh              # xbps + deb + appimage
./scripts/package.sh xbps        # nur .xbps (Void)
./scripts/package.sh deb         # nur .deb
./scripts/package.sh appimage    # nur .AppImage
```

Die Artefakte landen in `dist/`:

| Datei | Distribution | Installation |
|---------|--------------|-------------|
| `cmuspp-qt-<ver>_1.x86_64.xbps` | Void Linux | `xbps-rindex -a ./dist/cmuspp-qt-*.x86_64.xbps && sudo xbps-install --repository=./dist cmuspp-qt` |
| `cmuspp-qt_<ver>_amd64.deb`     | Debian / Ubuntu / Mint | `sudo apt install ./dist/cmuspp-qt_*_amd64.deb` |
| `cmuspp-qt-<ver>-x86_64.AppImage` | Portable | `chmod +x ./dist/cmuspp-qt-*.AppImage && ./dist/cmuspp-qt-*.AppImage` |

> **AppImage-Runtime-Abhängigkeiten**: benötigt die GStreamer-Plugins des Systems (nicht gebündelt):
> ```bash
> # Debian/Ubuntu
> sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-ugly gstreamer1.0-libav
> # Void
> sudo xbps-install gst-plugins-good1 gst-plugins-ugly1 gst-libav
> # Fedora
> sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-ugly-free gstreamer1-libav
> ```

Um GitHub Releases zu veröffentlichen, hänge die Dateien aus `dist/` manuell an (`.deb`, `.xbps` und `.AppImage` werden als binäre Assets akzeptiert).

## Verwendung

### Tastenkürzel

| Taste     | Aktion            |
|-----------|-------------------|
| `Leertaste` | Abspielen / Pause |
| `Links`    | Vorheriger Titel  |
| `Rechts`   | Nächster Titel    |
| `Hoch`     | Lauter            |
| `Runter`   | Leiser            |
| `M`        | Stummschaltung    |
| `Entf`     | Aus Playlist entfernen |
| `Enter`    | Ausgewählten Titel abspielen |
| `T`        | Theme-Auswahl öffnen/schließen |

### Bedienelemente

- **Playlist-Feld** — Doppelklick oder Enter zum Abspielen
- **Loop-Taste** schaltet: Off → Liste → Titel → Off
- **Shuffle** schaltet die zufällige Abspielreihenfolge um
- **Lautstärke-Schieber** (responsiv 60–120 px)
- **About-Taste** — Credits und Versionsinfo

## Themes

82 handverlesene XML-Themes im Verzeichnis `themes/`. Live umschalten über den Theme-Auswahl-Dialog (`T`-Taste oder Theme-Taste).

Vollständige Liste: [Theme-Index](RELEASES.md#themes)

| Kategorie | Themes |
|----------|--------|
| **Catppuccin** | frappe, macchiato, mocha (blue, lavender, mauve, pink, rosewater, sapphire) |
| **Tokyo Night** | storm, moon |
| **Gruvbox** | gruvbox-material, gruvboxalt |
| **Nord** | nord-aurora |
| **Rose Pine** | rose-pine, rose-pine-moon, rose-pine-moon-alt, rose-pine-alt |
| **Everforest** | everforest, everforest-alt, everforest-material |
| **Kanagawa** | dragon, kasumi, paper |
| **Solarized** | solarized, solarized-osaka |
| **Und mehr** | adw, atuel, ayu-*, breeze, cherry-blossom, cyberpunk, flexoki, github-dark, horizon, monokai, oxocarbon, zenbones, etc. |

## Lizenz

[MIT](LICENSE) — frei nutzbar, modifizierbar und verbreitbar.
