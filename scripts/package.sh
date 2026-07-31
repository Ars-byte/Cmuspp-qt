#!/bin/bash
# ═══════════════════════════════════════════════════════════════════════════
# package.sh — empaqueta CMUS++ Qt en .xbps, .deb y .AppImage (Linux x86_64)
# Uso:  ./scripts/package.sh [xbps|deb|appimage|all]   (default: all)
# Requiere haber corrido ./scripts/build.sh primero.
# Produce: dist/cmuspp-qt-_<ver>_.xbps
#          dist/cmuspp-qt_<ver>_amd64.deb
#          dist/cmuspp-qt-<ver>-x86_64.AppImage
# ═══════════════════════════════════════════════════════════════════════════
set -eu
cd "$(dirname "$0")/.."

# ── Config ────────────────────────────────────────────────────────────────
VERSION="${VERSION:-1.0.4}"
ARCH="${ARCH:-x86_64}"                       # xbps + AppImage
DEB_ARCH="${DEB_ARCH:-amd64}"               # .deb usa amd64
ROOT="$PWD"
STAGE="$PWD/dist/stage"
DIST="$PWD/dist"
TARGET="${1:-all}"

mkdir -p "$DIST"

if [ ! -x "$ROOT/build/cmuspp-qt" ]; then
    echo ">> Error: build/cmuspp-qt no existe. Corre ./scripts/build.sh primero."
    exit 1
fi

# ── Staging común (FHS bajo $STAGE/usr) ───────────────────────────────────
stage_install() {
    rm -rf "$STAGE"
    echo ">> Staging install en $STAGE ..."
    make -C "$ROOT/build" install INSTALL_ROOT="$STAGE"
    # permisos saneados
    chmod 0755 "$STAGE/usr/bin/cmuspp-qt"
    find "$STAGE" -type d -exec chmod 0755 {} \;
    find "$STAGE" -type f -exec chmod 0644 {} \;
    chmod 0755 "$STAGE/usr/bin/cmuspp-qt"
    chown -R 0:0 "$STAGE" 2>/dev/null || true
}

# ── .xbps ─────────────────────────────────────────────────────────────────
build_xbps() {
    command -v xbps-create >/dev/null 2>&1 || { echo ">> xbps-create no encontrado (solo Void). Skip."; return 0; }
    stage_install
    echo ">> Empaquetando .xbps (Void Linux, $ARCH) ..."
    local out="$DIST/cmuspp-qt-${VERSION}_1.${ARCH}.xbps"
    rm -f "$out"
    ( cd "$DIST" && xbps-create \
        --architecture "$ARCH" \
        --homepage "https://github.com/Ars-byte/Cmuspp-qt" \
        --license "MIT" \
        --maintainer "Ars-byte <https://github.com/Ars-byte>" \
        --desc "Minimal Qt5 music player with 82 XML themes" \
        --long-desc "CMUS++ Qt is a minimalist music player built with Qt5 Widgets and Qt Multimedia. Ships 82 hand-picked XML themes, manual loop/shuffle control, embedded cover-art display, auto Wayland with xcb fallback." \
        --pkgver "cmuspp-qt-${VERSION}_1" \
        --dependencies "qt5>=5.15 qt5-multimedia>=5.15 qt5-wayland>=5.15 gst-plugins-base1>=0 gst-plugins-good1>=0 gst-plugins-ugly1>=0 gst-libav>=0" \
        --tags "audio player multimedia qt" \
        --compression zstd \
        "$STAGE" )
    # Generar/actualizar el índice del repositorio local (xbps-rindex).
    # Sin el índice, xbps-install no puede resolver dependencias ni firmar el repo.
    echo ">> Actualizando índice del repositorio (xbps-rindex) ..."
    xbps-rindex -a "$DIST/cmuspp-qt-${VERSION}_1.${ARCH}.xbps"
    echo ">> Índice: $DIST/${ARCH}-repodata"
    echo ">> .xbps OK: $(ls -1 "$DIST"/cmuspp-qt-${VERSION}_1.${ARCH}.xbps)"
}

# ── .deb (manual con ar + tar+gzip, sin dpkg-deb) ─────────────────────────
build_deb() {
    stage_install
    echo ">> Empaquetando .deb ($DEB_ARCH) ..."
    command -v ar >/dev/null 2>&1 || { echo ">> 'ar' (binutils) no encontrado. En Void: sudo xbps-install binutils"; exit 1; }
    local work="$DIST/debwork"
    rm -rf "$work"; mkdir -p "$work"

    # 1) control.tar.gz
    mkdir -p "$work/control"
    cat > "$work/control/control" <<EOF
Package: cmuspp-qt
Version: ${VERSION}
Section: sound
Priority: optional
Architecture: ${DEB_ARCH}
Depends: libqt5core5a, libqt5gui5, libqt5widgets5, libqt5multimedia5, libqt5network5
Recommends: qt5-wayland, gstreamer1.0-plugins-good, gstreamer1.0-plugins-bad, gstreamer1.0-plugins-ugly, gstreamer1.0-libav
Maintainer: Ars-byte <https://github.com/Ars-byte>
Homepage: https://github.com/Ars-byte/Cmuspp-qt
Description: Minimal Qt5 music player with 82 XML themes
 CMUS++ Qt is a minimalist music player built with Qt5 Widgets and Qt
 Multimedia. Ships 82 hand-picked XML themes (Catppuccin, Tokyo Night,
 Gruvbox, Nord, Rose Pine, etc.), manual loop/shuffle and embedded
 cover-art display. Auto Wayland with xcb fallback.
EOF
    cat > "$work/control/postinst" <<'EOF'
#!/bin/sh
set -e
if [ -x /usr/bin/update-desktop-database ]; then update-desktop-database -q /usr/share/applications || true; fi
if [ -x /usr/bin/gtk-update-icon-cache ]; then gtk-update-icon-cache -q /usr/share/icons/hicolor || true; fi
exit 0
EOF
    chmod 0755 "$work/control/postinst"
    chmod 0644 "$work/control/control"
    ( cd "$work/control" && tar czf "$work/control.tar.gz" --owner=0 --group=0 --format=gnu . )

    # 2) data.tar.gz  (el árbol usr/ del stage)
    ( cd "$STAGE" && tar czf "$work/data.tar.gz" --owner=0 --group=0 --format=gnu usr )

    # 3) debian-binary
    printf '2.0\n' > "$work/debian-binary"

    # 4) armar .deb con ar r
    local out="$DIST/cmuspp-qt_${VERSION}_${DEB_ARCH}.deb"
    rm -f "$out"
    ( cd "$work" && ar r "$out" debian-binary control.tar.gz data.tar.gz )
    ar s "$out"
    echo ">> .deb OK: $(ls -1 "$out")"
    rm -rf "$work"
}

# ── AppImage (linuxdeploy + plugin-qt, descargados si faltan) ─────────────
build_appimage() {
    echo ">> Empaquetando .AppImage via linuxdeploy ..."
    stage_install
    local APPDIR="$DIST/AppDir"
    rm -rf "$APPDIR"
    cp -a "$STAGE" "$APPDIR"

    local tools="$DIST/.tools"
    mkdir -p "$tools"
    local LD="$tools/linuxdeploy" LDPQT="$tools/linuxdeploy-plugin-qt"

    if [ ! -x "$LD" ]; then
        echo ">> Descargando linuxdeploy..."
        wget -q "https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage" -O "$LD"
        chmod +x "$LD"
    fi
    if [ ! -x "$LDPQT" ]; then
        echo ">> Descargando linuxdeploy-plugin-qt..."
        wget -q "https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/linuxdeploy-plugin-qt-x86_64.AppImage" -O "$LDPQT"
        chmod +x "$LDPQT"
    fi

    export ARCH="$ARCH"
    export QMAKE="${QMAKE:-$(command -v qmake-qt5 || command -v qmake)}"
    export EXTRA_QT_MODULES="multimedia"
    export OUTPUT="$DIST/cmuspp-qt-${VERSION}-${ARCH}.AppImage"

    # linuxdeploy escoge AppRun; plugin-qt bundlea las Qt libs y plugins
    "$LD" --appdir "$APPDIR" \
        --desktop-file "$APPDIR/usr/share/applications/cmuspp-qt.desktop" \
        --icon-file "$APPDIR/usr/share/icons/hicolor/scalable/apps/cmuspp-qt.svg" \
        --executable "$APPDIR/usr/bin/cmuspp-qt" \
        --plugin qt \
        --output appimage

    echo ">> AppImage OK: $(ls -1 "$OUTPUT")"
    rm -rf "$APPDIR"
}

# ── Dispatcher ────────────────────────────────────────────────────────────
case "$TARGET" in
    xbps)      build_xbps ;;
    deb)       build_deb ;;
    appimage)  build_appimage ;;
    all)       build_xbps; build_deb; build_appimage ;;
    *) echo "Uso: $0 [xbps|deb|appimage|all]"; exit 1 ;;
esac

echo ""
echo "══════ RESULTADO en dist/ ══════"
ls -lh "$DIST" | grep -E 'cmuspp-qt.*\.(xbps|deb|AppImage)$' || true
echo ""
echo "Instalar:"
echo "  Void:     sudo xbps-install --repository=\$PWD/dist cmuspp-qt"
echo "  Debian:   sudo apt install ./dist/cmuspp-qt_${VERSION}_${DEB_ARCH}.deb"
echo "  Portable: ./dist/cmuspp-qt-${VERSION}-${ARCH}.AppImage"
