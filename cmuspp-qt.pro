QT       += core gui widgets multimedia
CONFIG   += c++17 release
CONFIG   += thread
DEFINES  += QT_NO_CAST_FROM_BYTEARRAY QT_NO_DEBUG_OUTPUT

# Embed themes como recurso del binario (acceso en runtime sin dependencias externas).
QMAKE_EXTRA_TARGETS += themes
RESOURCES += resources/icons.qrc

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

# Búsqueda de headers en subcarpetas
INCLUDEPATH += $$PWD/src/ui $$PWD/src/dialogs $$PWD/src/core
