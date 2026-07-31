#!/bin/sh
# ═══════════════════════════════════════════════════════════════════════════
# install-deps.sh — instala dependencias de build y runtime de CMUS++ Qt
# Soporta: Void Linux, Debian/Ubuntu, Fedora.
# Uso:
#   ./scripts/install-deps.sh          # detecta distro e instala build+runtime
#   ./scripts/install-deps.sh runtime  # solo dependencias de runtime
# ═══════════════════════════════════════════════════════════════════════════
set -eu

MODE="${1:-all}"   # all | runtime

detect_distro() {
    if [ -f /etc/void-release ]; then echo void
    elif command -v apt-get >/dev/null 2>&1; then echo debian
    elif command -v dnf >/dev/null 2>&1; then echo fedora
    else echo "unknown"; fi
}

install_void() {
    echo ">> Void Linux: actualizando repos..."
    sudo xbps-install -Sy || true
    if [ "$MODE" = "all" ]; then
        echo ">> Instalando deps de BUILD (Void)..."
        sudo xbps-install -y base-devel qt5-devel qt5-multimedia-devel \
            qt5-wayland-devel pkg-config
    fi
    echo ">> Instalando deps de RUNTIME (Void)..."
    sudo xbps-install -y qt5 qt5-multimedia qt5-wayland \
        gst-plugins-good1 gst-plugins-ugly1 gst-libav1 \
        gst-plugins-base1 gst-plugins-bad1 || true
}

install_debian() {
    if [ "$MODE" = "all" ]; then
        echo ">> Instalando deps de BUILD (Debian/Ubuntu)..."
        sudo apt-get update
        sudo apt-get install -y build-essential \
            qt5-qmake qtbase5-dev qtmultimedia5-dev \
            libqt5multimedia5-plugins qt5-wayland \
            pkg-config
    else
        sudo apt-get update
    fi
    echo ">> Instalando deps de RUNTIME (Debian/Ubuntu)..."
    sudo apt-get install -y libqt5core5a libqt5gui5 libqt5widgets5 \
        libqt5multimedia5 qt5-wayland \
        gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
        gstreamer1.0-plugins-ugly gstreamer1.0-libav || true
}

install_fedora() {
    if [ "$MODE" = "all" ]; then
        echo ">> Instalando deps de BUILD (Fedora)..."
        sudo dnf install -y gcc-c++ make qt5-qtbase-devel \
            qt5-qtmultimedia-devel qt5-qtwayland-devel pkgconf-pkg-config
    fi
    echo ">> Instalando deps de RUNTIME (Fedora)..."
    sudo dnf install -y qt5-qtbase qt5-qtmultimedia qt5-qtwayland \
        gstreamer1-plugins-good gstreamer1-plugins-bad-free \
        gstreamer1-plugins-ugly-free gstreamer1-libav || true
}

nixos_hint() {
    cat <<'HINT'

>> NixOS: usa el shell.nix del repo:
   nix-shell shell.nix --run 'qmake cmuspp-qt.pro && make'
   o decláalo en configuration.nix:
   environment.systemPackages = with pkgs; [ qt5.qmake qt5.qtbase qt5.qtmultimedia ];

HINT
}

DISTRO="$(detect_distro)"
case "$DISTRO" in
    void)    install_void ;;
    debian)  install_debian ;;
    fedora)  install_fedora ;;
    *) echo ">> Distros soportadas: Void, Debian/Ubuntu, Fedora."; nixos_hint; exit 1 ;;
esac

nixos_hint
echo ">> Listo. Ahora corre: ./scripts/build.sh"
