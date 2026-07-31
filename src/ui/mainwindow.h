#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QDir>
#include <QStringList>
#include <QTimer>
#include <QStatusBar>

class PlaylistWidget;
class CoverWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void loadDirectory(const QString &path);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void openDirectory();
    void playTrack(const QString &path);
    void togglePlayPause();
    void nextTrack();
    void prevTrack();
    void setVolume(int vol);
    void seek(int position);
    void updateDuration(qint64 duration);
    void updatePosition(qint64 position);
    void updateState(QMediaPlayer::State state);
    void updateMetaData();
    void onMediaError(QMediaPlayer::Error error);
    void showAbout();
    void showThemeSelector();
    void formatTimeLabel(qint64 pos, qint64 dur);

private:
    enum LoopMode { NoLoop, LoopList, LoopCurrent };

    void setupUI();
    void setupMenuBar();
    void loadCoverFromFile(const QString &audioPath);
    QString findCoverFile(const QString &dir) const;
    void applyThemeFile(const QString &xmlPath);
    void toggleLoop();
    void toggleShuffle();
    void updateLoopButton();
    void updateShuffleButton();
    void applyPlaybackMode();

    QMediaPlayer *m_player;
    QMediaPlaylist *m_playlist;

    PlaylistWidget *m_playlistWidget;
    CoverWidget    *m_coverWidget;
    QLabel   *m_titleLabel;
    QLabel   *m_artistLabel;
    QLabel   *m_timeLabel;
    QLabel   *m_durLabel;
    QStatusBar *m_statusBar;
    QSlider  *m_seekSlider;
    QSlider  *m_volumeSlider;
    QPushButton *m_playBtn;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;
    QPushButton *m_loopBtn;
    QPushButton *m_shuffleBtn;
    QPushButton *m_aboutBtn;
    QLabel   *m_coverDirLabel;

    QString m_currentDir;
    QTimer *m_metaTimer;
    bool    m_seeking;

    LoopMode m_loopMode;
    bool     m_shuffleMode;
};

#endif
