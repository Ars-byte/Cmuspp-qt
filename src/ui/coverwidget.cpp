#include "coverwidget.h"
#include <QPainter>
#include <QPaintEvent>

// Caratula máxima que conservamos en RAM (más grande es despilfarro).
static constexpr int COVER_MAX_PX = 512;

CoverWidget::CoverWidget(QWidget *parent)
    : QWidget(parent)
    , m_margin(4)
    , m_hasCover(false)
{
    setMinimumSize(96, 96);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setAutoFillBackground(false);
}

void CoverWidget::setMargin(int m) {
    m_margin = qMax(0, m);
    regenerateScaled();
    update();
}

void CoverWidget::setCover(const QPixmap &pixmap) {
    if (pixmap.isNull()) {
        clear();
        return;
    }

    // Downscale la fuente para no retener imágenes enormes en RAM.
    if (pixmap.width() > COVER_MAX_PX || pixmap.height() > COVER_MAX_PX) {
        m_cover = pixmap.scaled(COVER_MAX_PX, COVER_MAX_PX,
                                Qt::KeepAspectRatio,
                                Qt::SmoothTransformation);
    } else {
        m_cover = pixmap;
    }
    m_hasCover = true;
    regenerateScaled();
    update();
}

void CoverWidget::setCover(const QString &filePath) {
    QPixmap pm(filePath);
    if (pm.isNull()) {
        clear();
        return;
    }
    setCover(pm);
}

void CoverWidget::clear() {
    m_cover = QPixmap();
    m_scaled = QPixmap();
    m_hasCover = false;
    update();
}

void CoverWidget::resizeEvent(QResizeEvent *) {
    regenerateScaled();
}

void CoverWidget::regenerateScaled() {
    if (!m_hasCover || m_cover.isNull()) {
        m_scaled = QPixmap();
        return;
    }
    int w = width()  - 2 * m_margin;
    int h = height() - 2 * m_margin;
    if (w <= 0 || h <= 0) {
        m_scaled = QPixmap();
        return;
    }
    m_scaled = m_cover.scaled(w, h,
                              Qt::KeepAspectRatio,
                              Qt::SmoothTransformation);
}

void CoverWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // NO se pinta fondo ni tarjeta — el fondo del widget lo controla el
    // stylesheet del theme. Esto elimina los espacios blancos.

    if (!m_scaled.isNull()) {
        // Carátula centrada con margen mínimo, sin borde/sombra.
        int x = (width()  - m_scaled.width())  / 2;
        int y = (height() - m_scaled.height()) / 2;
        p.drawPixmap(x, y, m_scaled);
    } else {
        // Placeholder minimalista en texto plano (sin emoji).
        QColor ph = palette().color(QPalette::Disabled, QPalette::Text);
        p.setPen(QPen(ph, 1));
        QFont f = font();
        f.setPixelSize(qMax(10, qMin(width(), height()) / 18));
        f.setStyleHint(QFont::SansSerif);
        p.setFont(f);
        p.drawText(rect(), Qt::AlignCenter, "No cover");
    }
}
