#ifndef PLAYLISTWIDGET_H
#define PLAYLISTWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QStringList>

class PlaylistWidget : public QWidget {
    Q_OBJECT
public:
    explicit PlaylistWidget(QWidget *parent = nullptr);

    void setTracks(const QStringList &tracks);
    QStringList tracks() const { return m_allTracks; }
    int currentRow() const;
    QString currentTrack() const;
    void setCurrentRow(int row);
    void selectNext();
    void selectPrev();

signals:
    void trackSelected(const QString &path);
    void trackDoubleClicked(const QString &path);

private slots:
    void onFilterChanged(const QString &text);
    void onItemClicked(QListWidgetItem *item);
    void onItemDoubleClicked(QListWidgetItem *item);

private:
    QLineEdit *m_search;
    QListWidget *m_list;
    QStringList m_allTracks;
    QStringList m_titles;  // cache de nombres para no recrear QFileInfo
    void applyFilter(const QString &filter);
};

#endif
