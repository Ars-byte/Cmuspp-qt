#include "mainwindow.h"
#include "playlistwidget.h"
#include "coverwidget.h"
#include "aboutdialog.h"
#include "themeselector.h"
#include "../core/themeparser.h"

#include <QApplication>
#include <QMenuBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QFileDialog>
#include <QFileInfo>
#include <QDirIterator>
#include <QPixmap>
#include <QFile>
#include <QDir>
#include <QShortcut>
#include <QKeySequence>
#include <QRandomGenerator>
#include <QResizeEvent>
#include <QMediaObject>
#include <QSettings>
#include <QIcon>

// ── Extensiones de audio soportadas ──────────────────────────────────────
static const char *g_audioExts[] = {
    "mp3", "flac", "wav", "ogg", "opus", "aiff", "aif", "m4a", "wma", nullptr
};

static bool isAudio(const QString &name) {
    for (int i = 0; g_audioExts[i]; ++i)
        if (name.endsWith("." + QString(g_audioExts[i]), Qt::CaseInsensitive))
            return true;
    return false;
}

// ── Directorios donde buscar themes XML ────────────────────────────────────
static QStringList themeSearchPaths() {
    QStringList paths;
    // 1) themes/ relativo al binario (carpeta local del proyecto / AppImage)
    QString localThemes = QApplication::applicationDirPath() + "/themes";
    if (QDir(localThemes).exists())
        paths << localThemes;
    // 2) themes/ relativo al padre del binario (típico en builds dentro de un proyecto)
    QString upThemes = QApplication::applicationDirPath() + "/../themes";
    if (QDir(upThemes).exists())
        paths << upThemes;
    // 3) Instalación del sistema (xbps / deb / paquetes)
    for (const QString &sys : {QStringLiteral("/usr/share/cmuspp-qt/themes"),
                               QStringLiteral("/usr/local/share/cmuspp-qt/themes")}) {
        if (QDir(sys).exists())
            paths << sys;
    }
    // 4) Config del usuario
    QString cfgThemes = QDir::homePath() + "/.config/cmuspp/themes";
    if (QDir(cfgThemes).exists())
        paths << cfgThemes;
    return paths;
}

// ── Constructor ──────────────────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_player(new QMediaPlayer(this))
    , m_playlist(new QMediaPlaylist(this))
    , m_seeking(false)
    , m_loopMode(NoLoop)
    , m_shuffleMode(false)
{
    setWindowTitle("CMUS++");
    setWindowIcon(QIcon(":/icon.png"));
    setMinimumSize(420, 280);
    resize(1100, 680);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);  // sin tope al agrandar

    m_player->setPlaylist(m_playlist);
    connect(m_player, &QMediaPlayer::durationChanged, this, &MainWindow::updateDuration);
    connect(m_player, &QMediaPlayer::positionChanged,  this, &MainWindow::updatePosition);
    connect(m_player, &QMediaPlayer::stateChanged,     this, &MainWindow::updateState);
    connect(m_player, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error),
            this, &MainWindow::onMediaError);
    connect(m_player, SIGNAL(metaDataChanged()), this, SLOT(updateMetaData()));

    // Cambio de pista en la playlist → actualizar título y carátula.
    connect(m_playlist, &QMediaPlaylist::currentIndexChanged, this, [this](int idx) {
        if (idx >= 0 && idx < m_playlist->mediaCount()) {
            const QStringList &tracks = m_playlistWidget->tracks();
            if (idx < tracks.size()) {
                QString path = tracks.at(idx);
                QFileInfo fi(path);
                m_titleLabel->setText(fi.completeBaseName());
                m_artistLabel->setText(fi.absolutePath().section('/', -1));
                loadCoverFromFile(path);
                // Marcar la fila correspondiente en la playlist visual.
                m_playlistWidget->setCurrentRow(idx);
                // Aplicar loop: si terminó y hay loop, reiniciar.
            }
        }
    });

    // Fin de media → aplicar loop manualmente (QMediaPlaylist::Loop a veces es dudoso).
    connect(m_player, &QMediaPlayer::stateChanged, this, [this](QMediaPlayer::State s) {
        if (s == QMediaPlayer::StoppedState && m_loopMode == LoopCurrent) {
            m_player->play();
        }
    });

    // Timer para el reloj (500ms es suficiente y ahorra CPU).
    m_metaTimer = new QTimer(this);
    m_metaTimer->setInterval(500);
    connect(m_metaTimer, &QTimer::timeout, this, [this]() {
        if (m_player->state() != QMediaPlayer::StoppedState)
            formatTimeLabel(m_player->position(), m_player->duration());
    });

    setupUI();
    setupMenuBar();

    // Shortcuts
    auto addShortcut = [this](const QKeySequence &k, auto &&fn) {
        auto *s = new QShortcut(k, this);
        connect(s, &QShortcut::activated, this, std::forward<decltype(fn)>(fn));
    };
    addShortcut(Qt::Key_Space,       &MainWindow::togglePlayPause);
    addShortcut(Qt::Key_Right,       [this]{ seek(m_player->position() + 5000); });
    addShortcut(Qt::Key_Left,        [this]{ seek(m_player->position() - 5000); });
    addShortcut(Qt::Key_N,           &MainWindow::nextTrack);
    addShortcut(Qt::Key_P,           &MainWindow::prevTrack);
    addShortcut(Qt::Key_Up,          [this]{ setVolume(qMin(100, m_volumeSlider->value() + 5)); });
    addShortcut(Qt::Key_Down,        [this]{ setVolume(qMax(0,   m_volumeSlider->value() - 5)); });
    addShortcut(Qt::Key_O,           &MainWindow::openDirectory);
    addShortcut(Qt::Key_L,           [this]{ toggleLoop(); });
    addShortcut(Qt::Key_S,           [this]{ toggleShuffle(); });
    addShortcut(Qt::Key_T,           [this]{ showThemeSelector(); });

    // Cargar theme persistido en QSettings.
    QSettings s;
    QString savedTheme = s.value("theme").toString();
    if (!savedTheme.isEmpty() && QFile::exists(savedTheme))
        applyThemeFile(savedTheme);
}

MainWindow::~MainWindow() {}

// ── UI Setup — minimalista, sin iconos ────────────────────────────────────
void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(12, 12, 12, 8);
    mainLayout->setSpacing(10);

    // ── Splitter: cover + playlist ───────────────────────────────────
    QSplitter *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setChildrenCollapsible(false);
    splitter->setHandleWidth(2);

    // Izquierda: cover (sin padding extra para evitar espacios blancos).
    QWidget *coverContainer = new QWidget;
    coverContainer->setMinimumWidth(160);
    coverContainer->setMaximumWidth(700);  // permite achicar el cover al resize
    QVBoxLayout *coverLayout = new QVBoxLayout(coverContainer);
    coverLayout->setContentsMargins(0, 0, 0, 0);
    coverLayout->setSpacing(4);
    m_coverWidget = new CoverWidget;
    m_coverWidget->setMargin(4);
    m_coverDirLabel = new QLabel;
    m_coverDirLabel->setAlignment(Qt::AlignCenter);
    m_coverDirLabel->setWordWrap(true);
    coverLayout->addWidget(m_coverWidget, 1);
    coverLayout->addWidget(m_coverDirLabel);
    splitter->addWidget(coverContainer);

    // Derecha: playlist
    m_playlistWidget = new PlaylistWidget;
    splitter->addWidget(m_playlistWidget);

    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 3);
    mainLayout->addWidget(splitter, 1);

    // ── Now playing (título + artista) ───────────────────────────────
    QVBoxLayout *infoLayout = new QVBoxLayout;
    infoLayout->setSpacing(0);
    infoLayout->setContentsMargins(2, 0, 2, 0);
    m_titleLabel  = new QLabel("No track loaded");
    m_artistLabel = new QLabel;
    m_titleLabel->setStyleSheet("font-size: 13px; font-weight: 600;");
    m_artistLabel->setStyleSheet("font-size: 11px; opacity: 0.7;");
    infoLayout->addWidget(m_titleLabel);
    infoLayout->addWidget(m_artistLabel);
    mainLayout->addLayout(infoLayout);

    // ── Seek bar con tiempo a los lados ──────────────────────────────
    QHBoxLayout *seekLayout = new QHBoxLayout;
    seekLayout->setContentsMargins(2, 0, 2, 0);
    m_timeLabel = new QLabel("--:--");
    m_timeLabel->setMinimumWidth(38);
    m_timeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_durLabel = new QLabel("--:--");
    m_durLabel->setMinimumWidth(38);
    m_durLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_seekSlider = new QSlider(Qt::Horizontal);
    m_seekSlider->setRange(0, 0);
    m_seekSlider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(m_seekSlider, &QSlider::sliderPressed,  this, [this]{ m_seeking = true; });
    connect(m_seekSlider, &QSlider::sliderReleased, this, [this]{
        m_seeking = false;
        m_player->setPosition(m_seekSlider->value());
    });
    seekLayout->addWidget(m_timeLabel);
    seekLayout->addWidget(m_seekSlider, 1);
    seekLayout->addWidget(m_durLabel);
    mainLayout->addLayout(seekLayout);

    // ── Barra de controles — solo texto, minimalista ─────────────────
    QHBoxLayout *ctrlLayout = new QHBoxLayout;
    ctrlLayout->setContentsMargins(2, 0, 2, 0);
    ctrlLayout->setSpacing(8);

    auto mkBtn = [](const QString &text) {
        auto *b = new QPushButton(text);
        b->setFocusPolicy(Qt::NoFocus);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    };

    m_prevBtn = mkBtn("Prev");
    m_playBtn = mkBtn("Play");
    m_nextBtn = mkBtn("Next");

    m_loopBtn    = mkBtn("Loop: Off");
    m_shuffleBtn = mkBtn("Shuffle: Off");
    m_aboutBtn   = mkBtn("About");

    connect(m_loopBtn,    &QPushButton::clicked, this, [this]{ toggleLoop(); });
    connect(m_shuffleBtn, &QPushButton::clicked, this, [this]{ toggleShuffle(); });
    connect(m_aboutBtn,   &QPushButton::clicked, this, &MainWindow::showAbout);

    // Volumen: label "Vol" + slider
    QLabel *volLabel = new QLabel("Vol");
    volLabel->setStyleSheet("opacity: 0.7;");
    m_volumeSlider = new QSlider(Qt::Horizontal);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(70);
    m_volumeSlider->setMinimumWidth(60);
    m_volumeSlider->setMaximumWidth(120);
    m_volumeSlider->setFocusPolicy(Qt::NoFocus);
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::setVolume);

    // Layout: [About] [stretch] [Prev] [Play] [Next] | [Loop] [Shuffle] | [Vol] [slider] [stretch]
    ctrlLayout->addWidget(m_aboutBtn);
    ctrlLayout->addStretch();
    ctrlLayout->addWidget(m_prevBtn);
    ctrlLayout->addWidget(m_playBtn);
    ctrlLayout->addWidget(m_nextBtn);
    ctrlLayout->addSpacing(20);
    ctrlLayout->addWidget(m_loopBtn);
    ctrlLayout->addWidget(m_shuffleBtn);
    ctrlLayout->addSpacing(20);
    ctrlLayout->addWidget(volLabel);
    ctrlLayout->addWidget(m_volumeSlider);
    ctrlLayout->addStretch();
    mainLayout->addLayout(ctrlLayout);

    m_statusBar = statusBar();
    m_statusBar->setSizeGripEnabled(false);

    connect(m_prevBtn,  &QPushButton::clicked, this, &MainWindow::prevTrack);
    connect(m_playBtn,  &QPushButton::clicked, this, &MainWindow::togglePlayPause);
    connect(m_nextBtn,  &QPushButton::clicked, this, &MainWindow::nextTrack);
    connect(m_playlistWidget, &PlaylistWidget::trackDoubleClicked,
            this, &MainWindow::playTrack);
}

void MainWindow::setupMenuBar() {
    QMenuBar *mb = menuBar();

    QMenu *fileMenu = mb->addMenu("&File");
    fileMenu->addAction("Open Folder...", this, &MainWindow::openDirectory, QKeySequence("Ctrl+O"));
    fileMenu->addSeparator();
    fileMenu->addAction("Quit", this, &QMainWindow::close, QKeySequence("Ctrl+Q"));

    QMenu *playMenu = mb->addMenu("&Playback");
    playMenu->addAction("Play / Pause", this, &MainWindow::togglePlayPause, QKeySequence(Qt::Key_Space));
    playMenu->addAction("Next",        this, &MainWindow::nextTrack,       QKeySequence(Qt::Key_N));
    playMenu->addAction("Previous",    this, &MainWindow::prevTrack,       QKeySequence(Qt::Key_P));
    playMenu->addAction("Toggle Loop",    this, [this]{ toggleLoop(); },    QKeySequence(Qt::Key_L));
    playMenu->addAction("Toggle Shuffle", this, [this]{ toggleShuffle(); }, QKeySequence(Qt::Key_S));

    QMenu *viewMenu = mb->addMenu("&View");
    viewMenu->addAction("Appearance...", this, &MainWindow::showThemeSelector, QKeySequence(Qt::Key_T));
}

// ── Directorio de música ─────────────────────────────────────────────────
void MainWindow::openDirectory() {
    QString dir = QFileDialog::getExistingDirectory(
        this, "Select Music Folder",
        m_currentDir.isEmpty() ? QDir::homePath() : m_currentDir);
    if (!dir.isEmpty())
        loadDirectory(dir);
}

void MainWindow::loadDirectory(const QString &path) {
    m_currentDir = path;
    setWindowTitle("CMUS++ — " + QFileInfo(path).fileName());

    QStringList tracks;
    QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        if (isAudio(it.fileName()))
            tracks.append(it.filePath());
    }
    tracks.sort(Qt::CaseInsensitive);

    m_playlistWidget->setTracks(tracks);
    m_coverDirLabel->setText(QFileInfo(path).fileName());

    m_playlist->clear();
    for (const QString &t : tracks)
        m_playlist->addMedia(QUrl::fromLocalFile(t));

    if (!tracks.isEmpty()) {
        m_playlist->setCurrentIndex(0);
        loadCoverFromFile(tracks.first());
    }
}

// ── Reproducción ─────────────────────────────────────────────────────────
void MainWindow::playTrack(const QString &path) {
    int idx = m_playlistWidget->tracks().indexOf(path);
    if (idx >= 0) {
        m_playlist->setCurrentIndex(idx);
        m_player->play();
    }
}

void MainWindow::togglePlayPause() {
    if (m_player->state() == QMediaPlayer::PlayingState)
        m_player->pause();
    else
        m_player->play();
}

void MainWindow::nextTrack() {
    int count = m_playlist->mediaCount();
    if (count == 0) return;
    int idx = m_playlist->currentIndex();

    if (m_shuffleMode) {
        // Shuffle manual: índice aleatorio distinto del actual si hay >1.
        if (count > 1) {
            int next;
            do { next = QRandomGenerator::global()->bounded(count); }
            while (next == idx);
            m_playlist->setCurrentIndex(next);
        }
    } else {
        // Secuencial: avanzar con loop de lista al final.
        int next = idx + 1;
        if (next >= count) {
            if (m_loopMode == LoopList)
                next = 0;
            else
                return;  // fin de la lista, no loop
        }
        m_playlist->setCurrentIndex(next);
    }
    m_player->play();
}

void MainWindow::prevTrack() {
    int count = m_playlist->mediaCount();
    if (count == 0) return;
    int idx = m_playlist->currentIndex();

    if (m_player->position() > 3000) {
        m_player->setPosition(0);
        return;
    }

    if (m_shuffleMode) {
        if (count > 1) {
            int prev;
            do { prev = QRandomGenerator::global()->bounded(count); }
            while (prev == idx);
            m_playlist->setCurrentIndex(prev);
        }
    } else {
        int prev = idx - 1;
        if (prev < 0) {
            if (m_loopMode == LoopList)
                prev = count - 1;
            else
                prev = 0;
        }
        m_playlist->setCurrentIndex(prev);
    }
    m_player->play();
}

void MainWindow::setVolume(int vol) {
    m_player->setVolume(vol);
}

void MainWindow::seek(int position) {
    m_player->setPosition(qMax(0, position));
}

// ── Loop / Shuffle (controlados manualmente para que funcionen de verdad) ─
void MainWindow::toggleLoop() {
    // Ciclo: Off → Loop List → Loop Current Track → Off
    switch (m_loopMode) {
    case NoLoop:      m_loopMode = LoopList;    break;
    case LoopList:    m_loopMode = LoopCurrent; break;
    case LoopCurrent: m_loopMode = NoLoop;      break;
    }
    updateLoopButton();
    applyPlaybackMode();
}

void MainWindow::toggleShuffle() {
    m_shuffleMode = !m_shuffleMode;
    updateShuffleButton();
    applyPlaybackMode();
}

void MainWindow::updateLoopButton() {
    QString txt;
    switch (m_loopMode) {
    case NoLoop:      txt = "Loop: Off";       break;
    case LoopList:    txt = "Loop: List";      break;
    case LoopCurrent: txt = "Loop: Track";     break;
    }
    m_loopBtn->setText(txt);
}

void MainWindow::updateShuffleButton() {
    m_shuffleBtn->setText(m_shuffleMode ? "Shuffle: On" : "Shuffle: Off");
}

void MainWindow::applyPlaybackMode() {
    QMediaPlaylist::PlaybackMode pm;
    if (m_shuffleMode)
        pm = QMediaPlaylist::Random;  // se usa Random del Qt como aproximación;
                                        // pero ademas controlamos a mano en next/prev.
    else if (m_loopMode == LoopList)
        pm = QMediaPlaylist::Loop;
    else if (m_loopMode == LoopCurrent)
        pm = QMediaPlaylist::CurrentItemInLoop;
    else
        pm = QMediaPlaylist::Sequential;
    m_playlist->setPlaybackMode(pm);
}

// ── Callbacks del reproductor ────────────────────────────────────────────
void MainWindow::updateDuration(qint64 duration) {
    m_seekSlider->setRange(0, (int)duration);
    formatTimeLabel(m_player->position(), duration);
}

void MainWindow::updatePosition(qint64 position) {
    if (!m_seeking)
        m_seekSlider->setValue((int)position);
}

void MainWindow::updateState(QMediaPlayer::State state) {
    m_playBtn->setText(state == QMediaPlayer::PlayingState ? "Pause" : "Play");
    if (state == QMediaPlayer::PlayingState)
        m_metaTimer->start();
    else if (state == QMediaPlayer::StoppedState)
        m_metaTimer->stop();
}

void MainWindow::updateMetaData() {
    QString title  = m_player->metaData("Title").toString();
    QString artist = m_player->metaData("Author").toString();
    if (!title.isEmpty())  m_titleLabel->setText(title);
    if (!artist.isEmpty()) m_artistLabel->setText(artist);

    // Cover desde metadata del archivo (ID3 APIC).
    QVariant cov = m_player->metaData("CoverArtImage");
    if (!cov.isValid())
        cov = m_player->metaData("ThumbnailImage");
    if (cov.isValid()) {
        QPixmap pm = QPixmap::fromImage(cov.value<QImage>());
        if (!pm.isNull()) {
            m_coverWidget->setCover(pm);
            return;
        }
    }
    // Fallback: buscar cover.jpg/etc en el directorio.
    int idx = m_playlist->currentIndex();
    const QStringList &tracks = m_playlistWidget->tracks();
    if (idx >= 0 && idx < tracks.size())
        loadCoverFromFile(tracks.at(idx));
}

void MainWindow::onMediaError(QMediaPlayer::Error error) {
    if (error != QMediaPlayer::NoError) {
        m_statusBar->showMessage("Error: " + m_player->errorString(), 5000);
    }
}

// ── Cover art desde archivos del directorio ──────────────────────────────
void MainWindow::loadCoverFromFile(const QString &audioPath) {
    QFileInfo fi(audioPath);
    QString coverPath = findCoverFile(fi.absolutePath());
    if (!coverPath.isEmpty()) {
        QPixmap pm(coverPath);
        if (!pm.isNull()) {
            m_coverWidget->setCover(pm);
            return;
        }
    }
    m_coverWidget->clear();
}

QString MainWindow::findCoverFile(const QString &dir) const {
    static const char *names[] = {
        "cover.jpg", "cover.png", "cover.jpeg",
        "folder.jpg", "folder.png",
        "album.jpg", "album.png",
        "front.jpg", "front.png",
        "artwork.jpg", "artwork.png",
        nullptr
    };
    for (int i = 0; names[i]; ++i) {
        QString path = dir + "/" + names[i];
        if (QFile::exists(path))
            return path;
    }
    QDir d(dir);
    QStringList filters; filters << "*.jpg" << "*.jpeg" << "*.png";
    for (const QString &f : d.entryList(filters, QDir::Files, QDir::Name)) {
        QString lower = f.toLower();
        if (lower.contains("cover") || lower.contains("folder") ||
            lower.contains("album") || lower.contains("front")  ||
            lower.contains("artwork"))
            return d.absoluteFilePath(f);
    }
    QStringList all = d.entryList(filters, QDir::Files, QDir::Name);
    if (!all.isEmpty())
        return d.absoluteFilePath(all.first());
    return {};
}

// ── Themes (selector + aplicación de XML) ─────────────────────────────────
void MainWindow::showThemeSelector() {
    ThemeSelector dlg(themeSearchPaths(), this);
    if (dlg.exec() == QDialog::Accepted) {
        QString xmlPath = dlg.selectedThemePath();
        QString css     = dlg.selectedStyleSheet();
        if (!css.isEmpty()) {
            qApp->setStyleSheet(css);
            // Persistir el theme elegido.
            QSettings s;
            s.setValue("theme", xmlPath);
        } else {
            qApp->setStyleSheet("");
            QSettings s;
            s.remove("theme");
        }
    }
}

void MainWindow::applyThemeFile(const QString &xmlPath) {
    CmusTheme t;
    if (!ThemeParser::loadFromFile(xmlPath, t))
        return;
    QString css = ThemeParser::themeToStyleSheet(t);
    qApp->setStyleSheet(css);
}

void MainWindow::showAbout() {
    AboutDialog dlg(this);
    dlg.exec();
}

// ── Formato de tiempo ─────────────────────────────────────────────────────
static QString formatMs(qint64 ms) {
    int total = (int)(ms / 1000);
    int s = total % 60;
    int m = (total / 60) % 60;
    int h = total / 3600;
    if (h > 0)
        return QString("%1:%2:%3").arg(h).arg(m, 2, 10, QChar('0')).arg(s, 2, 10, QChar('0'));
    return QString("%1:%2").arg(m).arg(s, 2, 10, QChar('0'));
}

void MainWindow::formatTimeLabel(qint64 pos, qint64 dur) {
    if (dur <= 0) {
        m_timeLabel->setText("--:--");
        m_durLabel->setText("--:--");
        return;
    }
    m_timeLabel->setText(formatMs(pos));
    m_durLabel->setText(formatMs(dur));
}

// ── Eventos ───────────────────────────────────────────────────────────────
void MainWindow::closeEvent(QCloseEvent *event) {
    m_player->stop();
    QMainWindow::closeEvent(event);
}
