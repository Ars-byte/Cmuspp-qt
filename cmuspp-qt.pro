QT       += core gui widgets multimedia
CONFIG   += c++17 release
CONFIG   += thread
DEFINES  += QT_NO_CAST_FROM_BYTEARRAY QT_NO_DEBUG_OUTPUT

# Embed themes como recurso del binario (acceso en runtime sin dependencias externas).
QMAKE_EXTRA_TARGETS += themes

# Optimizaciones del compilador para reducir uso de recursos
QMAKE_CXXFLAGS += -Os -ffunction-sections -fdata-sections
QMAKE_LFLAGS   += -Wl,--as-needed -Wl,-gc-sections -s

TARGET    = cmuspp-qt
TEMPLATE  = app

# Fuentes agrupadas por componente
SOURCES += \
    main.cpp \
    src/ui/mainwindow.cpp \
    src/ui/coverwidget.cpp \
    src/ui/playlistwidget.cpp \
    src/dialogs/themeselector.cpp \
    src/dialogs/aboutdialog.cpp \
    src/core/themeparser.cpp

HEADERS += \
    src/ui/mainwindow.h \
    src/ui/coverwidget.h \
    src/ui/playlistwidget.h \
    src/dialogs/themeselector.h \
    src/dialogs/aboutdialog.h \
    src/core/themeparser.h

# Recurso empaquetado (icon.png) — embebido en el binario para About y window icon
RESOURCES += resources/resources.qrc

# Búsqueda de headers en subcarpetas
INCLUDEPATH += $$PWD/src/ui $$PWD/src/dialogs $$PWD/src/core

# ── Instalación (make install) ───────────────────────────────────────────
# Soporta DESTDIR y PREFIX para staging en empaquetadores (xbps/deb/AppImage).
isEmpty(PREFIX): PREFIX = /usr

# Binario
target.path  = $$PREFIX/bin
INSTALLS    += target

# Temas XML en share/cmuspp-qt/themes
themes.files  = $$PWD/themes/*.xml
themes.path   = $$PREFIX/share/cmuspp-qt/themes
INSTALLS     += themes

# Archivo .desktop
desktop.files  = $$PWD/resources/cmuspp-qt.desktop
desktop.path   = $$PREFIX/share/applications
INSTALLS      += desktop

# Icono SVG
icon.svg.files  = $$PWD/resources/cmuspp-qt.svg
icon.svg.path   = $$PREFIX/share/icons/hicolor/scalable/apps
INSTALLS       += icon.svg

# Icono PNG (256×256) — instalación estándar para menús y escritorio
icon.png.files  = $$PWD/resources/cmuspp-qt.png
icon.png.path   = $$PREFIX/share/icons/hicolor/256x256/apps
INSTALLS       += icon.png
