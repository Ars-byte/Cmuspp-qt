#ifndef THEMEPARSER_H
#define THEMEPARSER_H

#include <QString>
#include <QColor>
#include <QMap>
#include <QStringList>

QT_FORWARD_DECLARE_CLASS(QXmlStreamReader)

// ── Estructura de un theme de cmuspp ──────────────────────────────────────
// Reproduce el formato XML del cmuspp terminal:
//   <theme name="...">
//     <fg0  r="..." g="..." b="..."/>
//     <fg1  r="..." g="..." b="..."/>
//     <fg2  r="..." g="..." b="..."/>
//     <fg3  r="..." g="..." b="..."/>
//     <acc  r="..." g="..." b="..."/>
//     <warn r="..." g="..." b="..."/>
//     <bghdr  bgr="..." bgg="..." bgb="..." fgr="..." fgg="..." fgb="..."/>
//     <bgsel  .../>
//     <bgplay .../>
//     <bgstat .../>
//   </theme>
struct CmusTheme {
    QString name;
    QColor  fg0, fg1, fg2, fg3;
    QColor  acc, warn;
    QColor  hdrBg,  hdrFg;
    QColor  selBg,  selFg;
    QColor  playBg, playFg;
    QColor  statBg, statFg;
};

class ThemeParser {
public:
    // Parsea un archivo .xml de cmuspp. Devuelve true si OK.
    static bool loadFromFile(const QString &path, CmusTheme &out);

    // Convierte un theme cmuspp a una hoja de estilos Qt (QSS).
    static QString themeToStyleSheet(const CmusTheme &t);

    // Lista todos los .xml en un directorio.
    static QStringList listThemes(const QString &dir);
};

#endif
