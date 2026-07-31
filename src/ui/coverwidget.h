#ifndef COVERWIDGET_H
#define COVERWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QString>

class CoverWidget : public QWidget {
    Q_OBJECT
public:
    explicit CoverWidget(QWidget *parent = nullptr);

    // Establecer caratula (se downscalea para ahorrar memoria).
    void setCover(const QPixmap &pixmap);
    void setCover(const QString &filePath);
    void clear();
    QPixmap currentCover() const { return m_cover; }

    // Margen alrededor de la caratula (en píxeles).
    void setMargin(int m);
    int margin() const { return m_margin; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QPixmap m_cover;      // caratula original conservada a resolución moderada
    QPixmap m_scaled;     // cache re-escalada al tamaño actual
    int     m_margin;
    bool    m_hasCover;

    void regenerateScaled();
};

#endif
