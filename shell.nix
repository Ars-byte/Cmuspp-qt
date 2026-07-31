# shell.nix — entorno de desarrollo/build para NixOS y nix-shell
# Uso:
#   nix-shell            # entra al shell con deps de build
#   nix-shell --run 'qmake cmuspp-qt.pro && make'
{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  name = "cmuspp-qt-dev";

  nativeBuildInputs = with pkgs; [
    qt5.qmake
    qt5.wrapQtAppsHook
    pkg-config
    gcc
    gnumake
  ];

  buildInputs = with pkgs; [
    qt5.qtbase
    qt5.qtmultimedia
    qt5.qtwayland
    qt5.qttools            # para futuras lupdate/lrelease
    gst_all_1.gstreamer
    gst_all_1.gst-plugins-base
    gst_all_1.gst-plugins-good
    gst_all_1.gst-plugins-bad
    gst_all_1.gst-plugins-ugly
    gst_all_1.gst-libav
  ];

  # Para que qmake / el runtime encuentren los plugins de Qt
  shellHook = ''
    export QT_QPA_PLATFORM_PLUGIN_PATH="${pkgs.qt5.qtbase}/lib/qt-${pkgs.qt5.qtbase.version}/plugins/platforms"
  '';
}
