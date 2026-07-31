#include "playlistwidget.h"
#include <QFileInfo>

PlaylistWidget::PlaylistWidget(QWidget *parent)
    : QWidget(parent)
    , m_search(new QLineEdit)
    , m_list(new QListWidget)
{
    m_list->setUniformItemSizes(true);
    m_list->setAlternatingRowColors(false);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // Layout compacto y bonito
    m_list->setStyleSheet(
        "QListWidget { border: 1px solid palette(mid); border-radius: 6px; padding: 2px; }"
        "QListWidget::item { padding: 4px 8px; }"
        "QListWidget::item:selected { background: palette(highlight); color: palette(highlightedText); }"
    );

    QVBoxLayout *lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(6);

    m_search->setPlaceholderText("Search tracks...");
    m_search->setClearButtonEnabled(true);
    m_search->setStyleSheet(
        "QLineEdit { padding: 5px 8px; border: 1px solid palette(mid); border-radius: 6px; }"
    );

    lay->addWidget(m_search);
    lay->addWidget(m_list, 1);

    connect(m_search, &QLineEdit::textChanged, this, &PlaylistWidget::onFilterChanged);
    connect(m_list, &QListWidget::itemClicked, this, &PlaylistWidget::onItemClicked);
    connect(m_list, &QListWidget::itemDoubleClicked, this, &PlaylistWidget::onItemDoubleClicked);
}

void PlaylistWidget::setTracks(const QStringList &tracks) {
    // Pre-calcular titulos para no crear QFileInfo en cada filtrado (ahorra CPU/RAM).
    m_allTracks = tracks;
    m_titles.clear();
    m_titles.reserve(tracks.size());
    for (const QString &t : tracks)
        m_titles.append(QFileInfo(t).fileName());

    applyFilter(m_search->text());
}

int PlaylistWidget::currentRow() const {
    return m_list->currentRow();
}

QString PlaylistWidget::currentTrack() const {
    QListWidgetItem *item = m_list->currentItem();
    if (!item) return {};
    return item->data(Qt::UserRole).toString();
}

void PlaylistWidget::setCurrentRow(int row) {
    if (row >= 0 && row < m_list->count())
        m_list->setCurrentRow(row);
}

void PlaylistWidget::selectNext() {
    int r = m_list->currentRow();
    if (r < m_list->count() - 1)
        m_list->setCurrentRow(r + 1);
}

void PlaylistWidget::selectPrev() {
    int r = m_list->currentRow();
    if (r > 0)
        m_list->setCurrentRow(r - 1);
}

void PlaylistWidget::onFilterChanged(const QString &text) {
    applyFilter(text);
}

void PlaylistWidget::onItemClicked(QListWidgetItem *item) {
    if (item)
        emit trackSelected(item->data(Qt::UserRole).toString());
}

void PlaylistWidget::onItemDoubleClicked(QListWidgetItem *item) {
    if (item)
        emit trackDoubleClicked(item->data(Qt::UserRole).toString());
}

void PlaylistWidget::applyFilter(const QString &filter) {
    m_list->clear();

    if (filter.isEmpty()) {
        for (int i = 0; i < m_allTracks.size(); ++i) {
            QListWidgetItem *item = new QListWidgetItem(m_titles[i]);
            item->setData(Qt::UserRole, m_allTracks[i]);
            item->setToolTip(m_allTracks[i]);
            m_list->addItem(item);
        }
    } else {
        for (int i = 0; i < m_allTracks.size(); ++i) {
            if (m_titles[i].contains(filter, Qt::CaseInsensitive) ||
                m_allTracks[i].contains(filter, Qt::CaseInsensitive))
            {
                QListWidgetItem *item = new QListWidgetItem(m_titles[i]);
                item->setData(Qt::UserRole, m_allTracks[i]);
                item->setToolTip(m_allTracks[i]);
                m_list->addItem(item);
            }
        }
    }

    if (m_list->count() > 0)
        m_list->setCurrentRow(0);
}
