# Cmuspp-qt

<p align="center">
  <img src="cmuspp-qt.png" alt="Logo de CMUS++ Qt" width="160" />
</p>

Reproductor de música minimalista con Qt5, 82 themes XML, loop/shuffle y carátulas.

**Fundado en marzo de 2026 por [Ars-byte](https://github.com/Ars-byte)**

[English](README.md) · [Español](README.es.md) · [Deutsch](README.de.md)

![Linux](https://img.shields.io/badge/platform-linux-lightgrey)
![Qt5](https://img.shields.io/badge/Qt-5.15-green)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-brightgreen)
![Release](https://img.shields.io/badge/release-v1.0.4-blue)

---

## Características

- **UI minimalista** — Qt5 Widgets puro, sin cosas innecesarias, sin iconos, sin barras de herramientas
- **82 themes XML** — Catppuccin, Tokyo Night, Gruvbox, Nord, Rose Pine, Everforest, Kanagawa, Solarized y muchos más. Intercambio en vivo sin reiniciar.
- **Loop/shuffle manuales** — modos de loop Off / Lista / Pista, y shuffle activable. Sin depender del QMediaPlaylist propenso a bugs.
- **Carátulas** — muestra el arte del álbum embebido, sin bordes blancos, sin tarjetas con sombra
- **Ligero** — ~38 MB de memoria privada, binario de 161 KB stripped
- **Wayland nativo** — detecta Wayland automáticamente, hace fallback a xcb si Qt5 Wayland no está disponible

## Capturas de pantalla

<img width="1920" height="1080" alt="captura" src="https://github.com/user-attachments/assets/4b13daac-fbf8-413d-9cd8-704ccdc43f4f" />

## Instalar (desde Releases)

Descarga el paquete para tu distribución desde el
[**release v1.0.4**](https://github.com/Ars-byte/Cmuspp-qt/releases/tag/v1.0.4):

| Paquete | Distribución | Instalación |
|---------|--------------|-------------|
| `cmuspp-qt-1.0.4_1.x86_64.xbps` | Void Linux | ver comandos más abajo |
| `cmuspp-qt_1.0.4_amd64.deb` | Debian / Ubuntu / Mint | `sudo apt install ./cmuspp-qt_1.0.4_amd64.deb` |
| `cmuspp-qt-1.0.4-x86_64.AppImage` | Cualquiera (portable) | `chmod +x cmuspp-qt-1.0.4-x86_64.AppImage && ./cmuspp-qt-1.0.4-x86_64.AppImage` |

Enlaces de descarga directa:
```
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt-1.0.4_1.x86_64.xbps
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt_1.0.4_amd64.deb
https://github.com/Ars-byte/Cmuspp-qt/releases/download/v1.0.4/cmuspp-qt-1.0.4-x86_64.AppImage
```

**Void Linux** (requiere indexar el repositorio local con `xbps-rindex`):
```bash
# crea un dir de repo local y añade el paquete + su índice
mkdir -p ~/repo && cp cmuspp-qt-1.0.4_1.x86_64.xbps ~/repo/
xbps-rindex -a ~/repo/cmuspp-qt-1.0.4_1.x86_64.xbps
# instala desde el repositorio local (resuelve deps de runtime también de los repos del sistema)
sudo xbps-install --repository=~/repo cmuspp-qt
```

> **Dependencias de runtime del AppImage**: necesita los plugins de GStreamer del sistema (no se incluyen):
> ```bash
> # Debian/Ubuntu
> sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-ugly gstreamer1.0-libav
> # Void
> sudo xbps-install gst-plugins-good1 gst-plugins-ugly1 gst-libav
> # Fedora
> sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-ugly-free gstreamer1-libav
> ```

## Compilar

### Dependencias

- **Qt 5.15** — Core, Gui, Widgets, Multimedia (se recomienda el plugin Wayland)
- **qmake** (incluido en los paquetes de desarrollo de Qt5)
- **Compilador C++17** (gcc ≥ 9 / clang ≥ 10)
- **make**
- **Plugins de GStreamer** en runtime (para el decodificador de Qt Multimedia — mp3/flac/ogg)

### Instalar dependencias de build por distro

**Void Linux** (xbps):
```bash
sudo xbps-install -Sy base-devel qt5-devel qt5-multimedia-devel qt5-wayland-devel pkg-config
```
Dependencias de runtime:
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
Dependencias de runtime:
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
Dependencias de runtime:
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

### Inicio rápido (scripts)

El repo incluye tres scripts en `scripts/`:

```bash
git clone https://github.com/Ars-byte/Cmuspp-qt.git
cd Cmuspp-qt

./scripts/install-deps.sh        # instala deps de build + runtime (Void/Debian/Fedora)
./scripts/build.sh               # compila build/cmuspp-qt (release, stripped)
./scripts/package.sh             # genera .xbps + .deb + .AppImage en dist/
```

### Compilar desde el código fuente (manual)

```bash
qmake cmuspp-qt.pro
make -j"$(nproc)"
./build/cmuspp-qt
```

### Instalar en el sistema

```bash
sudo make install PREFIX=/usr     # /usr/bin/cmuspp-qt + themes + .desktop + icono
# o a un staging:
make install INSTALL_ROOT="$PWD/pkg" PREFIX=/usr
```

### Ejecutar

```bash
./build/cmuspp-qt
```

En Wayland, el reproductor detecta la plataforma automáticamente. Si `qt5-wayland` no está instalado, hace fallback a xcb.

## Empaquetado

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
| `cmuspp-qt-<ver>_1.x86_64.xbps` | Void Linux | `xbps-rindex -a ./dist/cmuspp-qt-*.x86_64.xbps && sudo xbps-install --repository=./dist cmuspp-qt` |
| `cmuspp-qt_<ver>_amd64.deb`     | Debian / Ubuntu / Mint | `sudo apt install ./dist/cmuspp-qt_*_amd64.deb` |
| `cmuspp-qt-<ver>-x86_64.AppImage` | Portable | `chmod +x ./dist/cmuspp-qt-*.AppImage && ./dist/cmuspp-qt-*.AppImage` |

> **Dependencias de runtime del AppImage**: necesita los plugins de GStreamer del sistema (no se incluyen):
> ```bash
> # Debian/Ubuntu
> sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-ugly gstreamer1.0-libav
> # Void
> sudo xbps-install gst-plugins-good1 gst-plugins-ugly1 gst-libav
> # Fedora
> sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-ugly-free gstreamer1-libav
> ```

Para subir a GitHub Releases, adjunta manualmente los archivos de `dist/` (la API acepta `.deb`, `.xbps` y `.AppImage` como assets binarios).

## Uso

### Atajos de teclado

| Tecla     | Acción            |
|-----------|-------------------|
| `Space`   | Reproducir / Pausa |
| `Left`    | Pista anterior    |
| `Right`   | Pista siguiente   |
| `Up`      | Subir volumen     |
| `Down`    | Bajar volumen     |
| `M`       | Silenciar         |
| `Delete`  | Quitar de la playlist |
| `Return`  | Reproducir pista seleccionada |
| `T`       | Abrir/cerrar selector de themes |

### Controles

- **Panel de playlist** — doble clic o Enter para reproducir
- **Botón Loop** cicla: Off → Lista → Pista → Off
- **Shuffle** activa/desactiva el orden aleatorio de reproducción
- **Slider de volumen** (responsive 60–120 px)
- **Botón About** — créditos e info de versión

## Themes

82 themes XML seleccionados a mano en el directorio `themes/`. Cámbialos en vivo desde el diálogo selector de themes (tecla `T` o botón de theme).

Lista completa: [Índice de themes](RELEASES.md#themes)

| Categoría | Themes |
|----------|--------|
| **Catppuccin** | frappe, macchiato, mocha (blue, lavender, mauve, pink, rosewater, sapphire) |
| **Tokyo Night** | storm, moon |
| **Gruvbox** | gruvbox-material, gruvboxalt |
| **Nord** | nord-aurora |
| **Rose Pine** | rose-pine, rose-pine-moon, rose-pine-moon-alt, rose-pine-alt |
| **Everforest** | everforest, everforest-alt, everforest-material |
| **Kanagawa** | dragon, kasumi, paper |
| **Solarized** | solarized, solarized-osaka |
| **Y más** | adw, atuel, ayu-*, breeze, cherry-blossom, cyberpunk, flexoki, github-dark, horizon, monokai, oxocarbon, zenbones, etc. |

## Licencia

[MIT](LICENSE) — libre de usar, modificar y distribuir.
