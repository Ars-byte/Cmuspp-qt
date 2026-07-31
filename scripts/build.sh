#!/bin/sh
# ═══════════════════════════════════════════════════════════════════════════
# build.sh — compila CMUS++ Qt (release) en cualquier distro con Qt5
# Uso: ./scripts/build.sh [qmake-flags...]
# Produce: build/cmuspp-qt (stripped)
# ═══════════════════════════════════════════════════════════════════════════
set -eu
cd "$(dirname "$0")/.."

# qmake con alias correcto por distro
QMAKE="${QMAKE:-}"
if [ -z "$QMAKE" ]; then
    if command -v qmake-qt5 >/dev/null 2>&1; then QMAKE="qmake-qt5"
    elif command -v qmake >/dev/null 2>&1;     then QMAKE="qmake"
    else echo ">> Error: qmake no encontrado. Ejecuta ./scripts/install-deps.sh"; exit 1; fi
fi

echo ">> Generando Makefile con $QMAKE..."
mkdir -p build
$QMAKE -o build/Makefile CONFIG+=release PREFIX=/usr "$@" cmuspp-qt.pro

echo ">> Compilando ($(nproc 2>/dev/null || echo 4) hilos)..."
make -C build -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

echo ">> Strip del binario..."
strip build/cmuspp-qt || true

echo ">> Build OK:"
ls -lh build/cmuspp-qt
echo ">> Para empaquetar ejecuta: ./scripts/package.sh"
