#include "themeparser.h"
#include <QFile>
#include <QXmlStreamReader>
#include <QDir>
#include <QFileInfo>

bool ThemeParser::loadFromFile(const QString &path, CmusTheme &out) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;

    QXmlStreamReader xml(&f);
    // Función local para leer atributos RGB con claves variables.
    auto readRgb = [&xml](const char *rk, const char *gk, const char *bk) -> QColor {
        int r = xml.attributes().value(QString::fromLatin1(rk)).toInt();
        int g = xml.attributes().value(QString::fromLatin1(gk)).toInt();
        int b = xml.attributes().value(QString::fromLatin1(bk)).toInt();
        return QColor(r, g, b);
    };

    while (!xml.atEnd()) {
        if (xml.readNext() != QXmlStreamReader::StartElement) continue;
        QString tag = xml.name().toString();

        if      (tag == "theme")   out.name = xml.attributes().value("name").toString();
        else if (tag == "fg0")     out.fg0     = readRgb("r","g","b");
        else if (tag == "fg1")     out.fg1     = readRgb("r","g","b");
        else if (tag == "fg2")     out.fg2     = readRgb("r","g","b");
        else if (tag == "fg3")     out.fg3     = readRgb("r","g","b");
        else if (tag == "acc")     out.acc     = readRgb("r","g","b");
        else if (tag == "warn")    out.warn    = readRgb("r","g","b");
        else if (tag == "bghdr")  { out.hdrBg  = readRgb("bgr","bgg","bgb");
                                   out.hdrFg  = readRgb("fgr","fgg","fgb"); }
        else if (tag == "bgsel")  { out.selBg  = readRgb("bgr","bgg","bgb");
                                   out.selFg  = readRgb("fgr","fgg","fgb"); }
        else if (tag == "bgplay") { out.playBg = readRgb("bgr","bgg","bgb");
                                   out.playFg = readRgb("fgr","fgg","fgb"); }
        else if (tag == "bgstat") { out.statBg = readRgb("bgr","bgg","bgb");
                                   out.statFg = readRgb("fgr","fgg","fgb"); }
    }
    f.close();

    if (out.name.isEmpty())
        out.name = QFileInfo(path).completeBaseName();

    return !xml.hasError();
}

QString ThemeParser::themeToStyleSheet(const CmusTheme &t) {
    QColor bg     = t.hdrBg.isValid() ? t.hdrBg : QColor(30, 30, 30);
    QColor bgDim  = bg.darker(120);
    QColor bgList = t.statBg.isValid() ? t.statBg.darker(110) : bg.darker(115);
    QColor fg     = t.fg0.isValid()   ? t.fg0   : QColor(220, 220, 220);
    QColor fgDim  = t.fg2.isValid()   ? t.fg2   : fg.darker(150);
    QColor sel    = t.selBg.isValid() ? t.selBg : QColor(44, 56, 88);
    QColor selFg  = t.selFg.isValid() ? t.selFg : fg;
    QColor accent = t.acc.isValid()  ? t.acc   : QColor(133, 153, 0);
    QColor statBg = t.statBg.isValid() ? t.statBg : bg.darker(130);
    QColor statFg = t.statFg.isValid() ? t.statFg : fgDim;

    QString css;
    css += QString("QMainWindow, QWidget { background-color: %1; color: %2; }").arg(bgDim.name(), fg.name());
    css += QString("QMenuBar, QMenu, QMenuBar::item { background-color: %1; color: %2; }").arg(bg.name(), fg.name());
    css += QString("QMenu::item:selected { background-color: %1; color: %2; }").arg(sel.name(), selFg.name());
    css += QString("QListWidget { background-color: %1; color: %2; border: 1px solid %3; }").arg(bgList.name(), fg.name(), fgDim.name());
    css += QString("QListWidget::item { padding: 4px 8px; border: none; }");
    css += QString("QListWidget::item:selected { background-color: %1; color: %2; }").arg(sel.name(), selFg.name());
    css += QString("QSlider::groove:horizontal { height: 4px; background: %1; border: none; }").arg(fgDim.name());
    css += QString("QSlider::sub-page:horizontal { background: %1; border: none; }").arg(accent.name());
    css += QString("QSlider::handle:horizontal { background: %1; width: 12px; height: 12px; margin: -5px 0; border-radius: 6px; }").arg(accent.lighter(115).name());
    css += QString("QPushButton { background-color: %1; color: %2; border: 1px solid %3; border-radius: 4px; padding: 6px 14px; }").arg(bg.lighter(115).name(), fg.name(), fgDim.name());
    css += QString("QPushButton:hover { background-color: %1; }").arg(sel.name());
    css += QString("QPushButton:pressed { background-color: %1; }").arg(accent.darker(120).name());
    css += QString("QCheckBox { color: %1; }").arg(fg.name());
    css += QString("QLineEdit { background-color: %1; color: %2; border: 1px solid %3; border-radius: 4px; padding: 4px 8px; }").arg(bgList.name(), fg.name(), fgDim.name());
    css += QString("QTextEdit { background-color: %1; color: %2; border: 1px solid %3; }").arg(bgList.name(), fg.name(), fgDim.name());
    css += QString("QStatusBar { background-color: %1; color: %2; }").arg(statBg.name(), statFg.name());
    css += QString("QLabel { color: %1; }").arg(fg.name());
    return css;
}

QStringList ThemeParser::listThemes(const QString &dir) {
    QStringList out;
    QDir d(dir);
    for (const QFileInfo &fi : d.entryInfoList({"*.xml"}, QDir::Files, QDir::Name))
        out.append(fi.absoluteFilePath());
    return out;
}
