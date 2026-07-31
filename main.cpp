#include <QApplication>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QCommandLineParser>
#include <QCommandLineOption>
#include <QLibraryInfo>
#include <cstdio>
#include "mainwindow.h"

// ── Auto-seleccionar plataforma ──────────────────────────────────────────
// Verifica si el plugin de la plataforma pedida existe realmente.
// Si QT_QPA_PLATFORM apunta a "wayland" pero qt5-wayland no está instalado,
// forzamos xcb automáticamente para evitar el crash de inicialización.
static void ensurePlatformPlugin() {
    QByteArray requested = qgetenv("QT_QPA_PLATFORM");

    // Si no se pidió nada, Qt autodetecta (en sway caería a wayland y crashea).
    // Si se pidió "wayland", verificar que el plugin exista. Si no, usar xcb.
    bool needCheck = requested.isEmpty() || requested == "wayland";
    if (!needCheck)
        return;  // El usuario pidió algo distinto (xcb, offscreen, etc.) — respetarlo.

    // Construir el path esperado del plugin: <plugin_path>/platforms/libq<platform>.so
    QString pluginDir = QLibraryInfo::location(QLibraryInfo::PluginsPath);
    QString platformToCheck = requested.isEmpty() ? QStringLiteral("wayland")
                                                   : QString::fromLocal8Bit(requested);
    QString libPath = pluginDir + "/platforms/libq" + platformToCheck + ".so";

    if (!QFile::exists(libPath)) {
        // El plugin pedido no existe → forzar xcb (siempre disponible con Qt5).
        qputenv("QT_QPA_PLATFORM", "xcb");
    }
}

int main(int argc, char *argv[]) {
    // ── Optimizaciones de memoria antes de crear QApplication ────────────────
    // Reducir logs (silencian qpa/multimedia), evitar plugins innecesarios,
    // y usar accesibilidad apagada (no screen-reader).
    qputenv("QT_LOGGING_RULES", "*.debug=false;qt.qpa.*=false;qt.multimedia.*=false");
    qputenv("QT_NO_ACCESSIBILITY", "1");
    qputenv("QT_USE_PHYSICAL_DPI", "0");

    // Forzar xcb si wayland no está disponible (evitar crash en sway sin qt5-wayland).
    ensurePlatformPlugin();

    QApplication app(argc, argv);
    app.setApplicationName("CMUS++");
    app.setApplicationVersion("1.0.4");
    app.setOrganizationName("cmuspp");

    // ── Línea de comandos ────────────────────────────────────────────────
    QCommandLineParser parser;
    parser.setApplicationDescription("CMUS++ — Qt music player");
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption dirOpt({"d", "dir"}, "Music directory to open.", "dir");
    parser.addOption(dirOpt);
    parser.process(app);

    // ── Cargar theme guardado en config si existe ──────────────────────────
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QString themePath = configDir + "/theme.css";
    if (QFile::exists(themePath)) {
        QFile f(themePath);
        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QString css = f.readAll();
            if (!css.isEmpty())
                app.setStyleSheet(css);
            f.close();
        }
    }

    MainWindow win;

    // ── Determinar directorio inicial ───────────────────────────────────
    QString startDir;
    if (parser.isSet(dirOpt))
        startDir = parser.value(dirOpt);
    else if (parser.positionalArguments().size() >= 1)
        startDir = parser.positionalArguments().first();

    if (!startDir.isEmpty()) {
        QDir dir(startDir);
        if (dir.exists())
            win.loadDirectory(dir.absolutePath());
    }

    win.show();
    return app.exec();
}
