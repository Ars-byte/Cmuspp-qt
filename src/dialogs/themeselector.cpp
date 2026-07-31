#include "themeselector.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QPushButton>
#include <QLabel>
#include <QDir>
#include <QFileInfo>
#include <QHeaderView>
#include <QSet>

ThemeSelector::ThemeSelector(const QStringList &searchPaths, QWidget *parent)
    : QDialog(parent)
    , m_searchPaths(searchPaths)
    , m_list(new QListWidget)
    , m_preview(new QTextEdit)
{
    setWindowTitle("Select Theme");
    setMinimumSize(640, 440);
    resize(760, 540);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QSplitter *split = new QSplitter(Qt::Horizontal);

    // Izquierda: lista de themes.
    QWidget *leftW = new QWidget;
    QVBoxLayout *leftL = new QVBoxLayout(leftW);
    leftL->setContentsMargins(0, 0, 0, 0);
    leftL->addWidget(new QLabel("Themes:"));
    leftL->addWidget(m_list, 1);
    split->addWidget(leftW);

    // Derecha: preview del QSS generado.
    QWidget *rightW = new QWidget;
    QVBoxLayout *rightL = new QVBoxLayout(rightW);
    rightL->setContentsMargins(0, 0, 0, 0);
    rightL->addWidget(new QLabel("Generated stylesheet (preview):"));
    m_preview->setReadOnly(true);
    rightL->addWidget(m_preview, 1);
    split->addWidget(rightW);

    split->setStretchFactor(0, 1);
    split->setStretchFactor(1, 2);
    mainLayout->addWidget(split, 1);

    // Botones.
    QHBoxLayout *btnL = new QHBoxLayout;
    btnL->addStretch();
    QPushButton *resetBtn = new QPushButton("Reset to default");
    QPushButton *applyBtn  = new QPushButton("Apply");
    QPushButton *closeBtn  = new QPushButton("Close");
    btnL->addWidget(resetBtn);
    btnL->addWidget(applyBtn);
    btnL->addWidget(closeBtn);
    mainLayout->addLayout(btnL);

    connect(m_list, &QListWidget::currentRowChanged, this, &ThemeSelector::onThemeChanged);
    connect(applyBtn,  &QPushButton::clicked, this, &ThemeSelector::onApply);
    connect(resetBtn,  &QPushButton::clicked, this, &ThemeSelector::onReset);
    connect(closeBtn,  &QPushButton::clicked, this, &QDialog::reject);

    loadThemes();
    if (m_list->count() > 0)
        m_list->setCurrentRow(0);
}

void ThemeSelector::loadThemes() {
    m_list->clear();
    m_pathByName.clear();

    m_list->addItem("Default");
    m_pathByName["Default"] = "";

    // Recorrer cada directorio de búsqueda, listando archivos .xml.
    QSet<QString> seen;  // evitar duplicados si varias rutas contienen el mismo nombre.
    for (const QString &searchPath : m_searchPaths) {
        QStringList files = ThemeParser::listThemes(searchPath);
        for (const QString &path : files) {
            QString name = QFileInfo(path).completeBaseName();
            if (seen.contains(name)) continue;
            seen.insert(name);
            m_list->addItem(name);
            m_pathByName[name] = path;
        }
    }
}

void ThemeSelector::onThemeChanged(int row) {
    if (row < 0 || row >= m_list->count()) return;
    QString name = m_list->item(row)->text();

    if (name == "Default" || !m_pathByName.contains(name)) {
        m_preview->setPlainText("(no stylesheet — QStyle por defecto del sistema)");
        return;
    }
    CmusTheme t;
    if (!ThemeParser::loadFromFile(m_pathByName.value(name), t)) {
        m_preview->setPlainText("Error al cargar " + m_pathByName.value(name));
        return;
    }
    QString css = ThemeParser::themeToStyleSheet(t);
    m_preview->setPlainText(css.left(4000));
}

void ThemeSelector::onApply() {
    int row = m_list->currentRow();
    if (row < 0) return;
    QString name = m_list->item(row)->text();

    if (name == "Default" || !m_pathByName.contains(name)) {
        m_selectedPath.clear();
        m_selectedCss.clear();
    } else {
        m_selectedPath = m_pathByName.value(name);
        CmusTheme t;
        if (ThemeParser::loadFromFile(m_selectedPath, t))
            m_selectedCss = ThemeParser::themeToStyleSheet(t);
    }
    accept();
}

void ThemeSelector::onReset() {
    m_selectedPath.clear();
    m_selectedCss.clear();
    accept();
}
