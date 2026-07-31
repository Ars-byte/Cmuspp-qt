#ifndef THEMESELECTOR_H
#define THEMESELECTOR_H

#include <QDialog>
#include <QListWidget>
#include <QTextEdit>
#include <QStringList>
#include <QMap>
#include "../core/themeparser.h"

class ThemeSelector : public QDialog {
    Q_OBJECT
public:
    explicit ThemeSelector(const QStringList &searchPaths, QWidget *parent = nullptr);

    // Ruta del archivo .xml seleccionado (vacío si es "Default").
    QString selectedThemePath() const { return m_selectedPath; }

    // Hoja de estilos Qt generada a partir del theme seleccionado.
    QString selectedStyleSheet() const { return m_selectedCss; }

private slots:
    void onThemeChanged(int row);
    void onApply();
    void onReset();

private:
    void loadThemes();

    QStringList m_searchPaths;
    QListWidget *m_list;
    QTextEdit *m_preview;

    // nombre mostrado → ruta .xml
    QMap<QString, QString> m_pathByName;

    QString m_selectedPath;
    QString m_selectedCss;
};

#endif
