#include "mainwindow.h"
#include <QListWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QRandomGenerator>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QInputDialog>
#include <QFileInfo>
#include <QTime>
#include <QVariant>
#include <QImage>
#include <QPixmap>
#include <QToolButton>
#include <QWidgetAction>
#include <QMenu>
#include <QDir>
#include <QSettings>
#include <QApplication>
#include <QScreen>
#include <QComboBox>
#include <QCheckBox>
#include <QRadioButton>
#include <QFrame>
#include <QScrollArea>


void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // --- Sidebar ---
    sidebar = new QListWidget;
    sidebar->addItem("🏠  Home");
    sidebar->addItem("🎵  Music Library");
    sidebar->addItem("📃  Play Queue");
    sidebar->addItem("📂  Playlists");

    // Spacer to push Settings down
    QListWidgetItem *spacerItem = new QListWidgetItem("");
    spacerItem->setFlags(Qt::NoItemFlags);
    spacerItem->setSizeHint(QSize(0, 550));
    sidebar->addItem(spacerItem);

    sidebar->addItem("⚙️  Settings");
    sidebar->setFixedWidth(200);

    contentArea = new QStackedWidget;

    QHBoxLayout *topLayout = new QHBoxLayout;
    topLayout->addWidget(sidebar);
    topLayout->addWidget(contentArea, 1);

    // --- Home Page ---
    QWidget *homePage = new QWidget;
    QVBoxLayout *homeLayout = new QVBoxLayout(homePage);

    QLabel *homeTitle = new QLabel("Home");
    homeTitle->setStyleSheet("font-size: 24px; font-weight: bold;");
    homeLayout->addWidget(homeTitle, 0, Qt::AlignLeft);

    homeLayout->addStretch();

    QHBoxLayout *contentLayout = new QHBoxLayout;

    QLabel *illustration = new QLabel("🎧");
    illustration->setFixedSize(200, 200);
    illustration->setAlignment(Qt::AlignCenter);
    illustration->setStyleSheet(
        "QLabel { background-color: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "stop:0 #ff6a00, stop:1 #ee0979); border-radius: 100px; font-size: 48px; }"
    );

    QVBoxLayout *textLayout = new QVBoxLayout;
    textLayout->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    QLabel *headline = new QLabel("Meet the new Media Player");
    headline->setStyleSheet("font-size: 20px; font-weight: bold;");

    QLabel *description = new QLabel("Use this app to play your audio files and explore your personal libraries.");
    description->setWordWrap(true);
    description->setStyleSheet("color: #cccccc;");

    openFilesBtn = new QPushButton("Open file(s) ▼");

    // Dropdown menu
    QMenu *openMenu = new QMenu(this);
    openFilesAction  = openMenu->addAction("📂 Open file(s)");
    openFolderAction = openMenu->addAction("📁 Open folder");
    openUrlAction    = openMenu->addAction("🌐 Open URL");
    openFilesBtn->setMenu(openMenu);

    textLayout->addWidget(headline, 0, Qt::AlignLeft);
    textLayout->addWidget(description, 0, Qt::AlignLeft);
    textLayout->addSpacing(10);
    textLayout->addWidget(openFilesBtn, 0, Qt::AlignLeft);

    contentLayout->addWidget(illustration, 0, Qt::AlignVCenter);
    contentLayout->addSpacing(40);
    contentLayout->addLayout(textLayout);

    homeLayout->addLayout(contentLayout);
    homeLayout->addStretch();

    contentArea->addWidget(homePage);

    // --- Music Library Page ---
    libraryPage = new QWidget;
    QVBoxLayout *libraryLayout = new QVBoxLayout(libraryPage);
    //title
    QLabel *libraryTitle = new QLabel("Music Library");
    libraryTitle->setStyleSheet("font-size: 24px; font-weight: bold;");
    libraryLayout->addWidget(libraryTitle, 0, Qt::AlignLeft);
    //song list
    libraryList = new QListWidget;
    libraryList->setStyleSheet("QListWidget { background-color: #202020; color: white; }");
    libraryLayout->addWidget(libraryList, 1);
    //Add to stacked widget
    contentArea->addWidget(libraryPage);



    // --- Play Queue Page ---
    queuePage = new QWidget;
    QVBoxLayout *queueLayout = new QVBoxLayout(queuePage);
    QLabel *queueTitle = new QLabel("Play Queue");
    queueTitle->setStyleSheet("font-size: 24px; font-weight: bold;");
    queueLayout->addWidget(queueTitle, 0, Qt::AlignLeft);
    queueList = new QListWidget;
    queueList->setStyleSheet("QListWidget { background-color: #202020; color: white; }");

    queueLayout->addWidget(queueList);
    contentArea->addWidget(queuePage);



    // --- Playlists Page ---
    playlistsPage = new QWidget;
    QVBoxLayout *playlistsLayout = new QVBoxLayout(playlistsPage);

    // Title
    QLabel *playlistsTitle = new QLabel("Playlists");
    playlistsTitle->setStyleSheet("font-size: 24px; font-weight: bold;");
    playlistsLayout->addWidget(playlistsTitle, 0, Qt::AlignLeft);

    // Playlist list
    playlistList = new QListWidget;
    playlistList->setStyleSheet("QListWidget { background-color: #202020; color: white; }");
    playlistsLayout->addWidget(playlistList, 1);

    // Add to Playlist button
    addToPlaylistBtn = new QPushButton("Add to Playlist");
    addToPlaylistBtn->setStyleSheet("font-size: 16px; padding: 6px;");
    playlistsLayout->addWidget(addToPlaylistBtn, 0, Qt::AlignLeft);

    // Add page to stacked widget
    contentArea->addWidget(playlistsPage);

    // ================= SETTINGS PAGE =================
    QWidget *settingsPage = new QWidget;
    QVBoxLayout *settingsMainLayout = new QVBoxLayout(settingsPage);
    QLabel *settingsTitle = new QLabel("Settings");
    settingsTitle->setStyleSheet("font-size: 28px; font-weight: bold;");

    settingsMainLayout->addWidget(settingsTitle);


    // Scroll Area
    QScrollArea *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);

    QWidget *scrollContent = new QWidget;
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);

    // ================= STYLES =================
    QString buttonStyle = R"(
QPushButton {
    background-color:#3a3a3a;
    color:white;
    border-radius:8px;
    padding:6px 12px;
}
QPushButton:hover {
    background-color:#505050;
}
QPushButton:pressed {
    background-color:#ff8800;
}
)";

    QString radioStyle = R"(
QRadioButton {
    color: white;
    spacing: 8px;
}
QRadioButton::indicator {
    width: 16px;
    height: 16px;
    border-radius: 8px;
    border: 2px solid #aaaaaa;
    background: transparent;
}
QRadioButton::indicator:checked {
    background-color: #ff8800;
    border: 2px solid #ff8800;
}
)";

    QString toggleStyle = R"(
QCheckBox::indicator {
    width: 40px;
    height: 20px;
    border-radius: 10px;
    background: #555;
}
QCheckBox::indicator:checked {
    background: #ff8800;
}
)";

    // ================= LIBRARIES =================
    QLabel *libHeader = new QLabel("Libraries");
    libHeader->setStyleSheet("font-size:18px; font-weight:bold;");
    scrollLayout->addWidget(libHeader);

    QFrame *musicCard = new QFrame;
    musicCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QVBoxLayout *musicLayout = new QVBoxLayout(musicCard);

    QHBoxLayout *topRow = new QHBoxLayout;
    QLabel *musicLabel = new QLabel("Music library locations");

    addMusicFolderBtn = new QPushButton("Add folder");
    QToolButton *expandBtn = new QToolButton;
    expandBtn->setText("⌄");
    expandBtn->setCheckable(true);
    expandBtn->setChecked(true);

    addMusicFolderBtn->setStyleSheet(buttonStyle);

    topRow->addWidget(musicLabel);
    topRow->addStretch();
    topRow->addWidget(addMusicFolderBtn);
    topRow->addWidget(expandBtn);

    musicLayout->addLayout(topRow);

    // Folder container
    QWidget *folderContainer = new QWidget;
    folderLayout = new QVBoxLayout(folderContainer);


    QString fullPath = QDir::homePath() + "/Music";

    QWidget *rowWidget = new QWidget(folderContainer);
    QHBoxLayout *pathRow = new QHBoxLayout(rowWidget);

    QLabel *pathLabel = new QLabel(fullPath);
    pathLabel->setStyleSheet("color:#bbbbbb;");
    pathLabel->setProperty("fullPath", fullPath);

    QPushButton *removeBtn = new QPushButton("✖");
    removeBtn->setFixedSize(25,25);
    removeBtn->setStyleSheet("background:#444; border-radius:10px;");

    pathRow->addWidget(pathLabel);
    pathRow->addStretch();
    pathRow->addWidget(removeBtn);
    musicLayout->addWidget(folderContainer);
    folderLayout->addWidget(rowWidget);

    // Remove logic
    connect(removeBtn, &QPushButton::clicked, this, [=]() {
        QString path = pathLabel->property("fullPath").toString();

        playlist.removeAll(path);

        for (int i = 0; i < libraryList->count(); ++i) {
            if (libraryList->item(i)->data(Qt::UserRole).toString() == path) {
                delete libraryList->takeItem(i);
                break;
            }
        }

        rowWidget->deleteLater();
        saveLibrary();
    });

    // Expand
    connect(expandBtn, &QToolButton::clicked, this, [=]() {
        folderContainer->setVisible(expandBtn->isChecked());
    });

    scrollLayout->addWidget(musicCard);

    // Refresh
    QFrame *refreshCard = new QFrame;
    refreshCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QHBoxLayout *refreshLayout = new QHBoxLayout(refreshCard);

    QLabel *refreshLabel = new QLabel("Refresh libraries");
    refreshBtn = new QPushButton("Refresh");
    refreshBtn->setStyleSheet(buttonStyle);

    refreshLayout->addWidget(refreshLabel);
    refreshLayout->addStretch();
    refreshLayout->addWidget(refreshBtn);

    scrollLayout->addWidget(refreshCard);

    // ================= PERSONALIZATION =================
    QLabel *perHeader = new QLabel("Personalization");
    perHeader->setStyleSheet("font-size:18px; font-weight:bold;");
    scrollLayout->addWidget(perHeader);

    // Theme
    QLabel *themeHeader = new QLabel("App theme");
    scrollLayout->addWidget(themeHeader);

    QFrame *themeCard = new QFrame;
    themeCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QVBoxLayout *themeLayout = new QVBoxLayout(themeCard);

    light = new QRadioButton("Light");
    dark = new QRadioButton("Dark");
    system = new QRadioButton("Use system setting");

    light->setStyleSheet(radioStyle);
    dark->setStyleSheet(radioStyle);
    system->setStyleSheet(radioStyle);

    themeLayout->addWidget(light);
    themeLayout->addWidget(dark);
    themeLayout->addWidget(system);

    scrollLayout->addWidget(themeCard);

    // Accent
    QLabel *accentHeader = new QLabel("Accent color");
    scrollLayout->addWidget(accentHeader);

    QFrame *accentCard = new QFrame;
    accentCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QVBoxLayout *accentLayout = new QVBoxLayout(accentCard);

    zest = new QRadioButton("Zest (default)");
    blue = new QRadioButton("Blue");

    zest->setStyleSheet(radioStyle);
    blue->setStyleSheet(radioStyle);

    accentLayout->addWidget(zest);
    accentLayout->addWidget(blue);

    scrollLayout->addWidget(accentCard);

    // ================= MEDIA INFO =================
    QLabel *mediaHeader = new QLabel("Media info");
    scrollLayout->addWidget(mediaHeader);

    QFrame *mediaCard = new QFrame;
    mediaCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QHBoxLayout *mediaLayout = new QHBoxLayout(mediaCard);

    QLabel *mediaText = new QLabel("Look up missing album art");
    mediaToggle = new QCheckBox;
    mediaToggle->setChecked(true);
    mediaToggle->setStyleSheet(toggleStyle);

    mediaLayout->addWidget(mediaText);
    mediaLayout->addStretch();
    mediaLayout->addWidget(mediaToggle);

    scrollLayout->addWidget(mediaCard);

    // ================= PRIVACY =================
    QLabel *privacyHeader = new QLabel("Privacy");
    scrollLayout->addWidget(privacyHeader);

    QFrame *privacyCard = new QFrame;
    privacyCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QHBoxLayout *privacyLayout = new QHBoxLayout(privacyCard);

    QLabel *privacyText = new QLabel("Remember recent media");
    rememberCheck = new QCheckBox;
    rememberCheck->setChecked(true);
    rememberCheck->setStyleSheet(toggleStyle);

    privacyLayout->addWidget(privacyText);
    privacyLayout->addStretch();
    privacyLayout->addWidget(rememberCheck);

    scrollLayout->addWidget(privacyCard);

    // ================= ABOUT =================
    QLabel *aboutHeader = new QLabel("About");
    aboutHeader->setStyleSheet("font-size:18px; font-weight:bold;");
    scrollLayout->addWidget(aboutHeader);

    QFrame *aboutCard = new QFrame;
    aboutCard->setStyleSheet("background:#2d2d2d; border-radius:12px;");
    QVBoxLayout *aboutLayout = new QVBoxLayout(aboutCard);

    QLabel *aboutText = new QLabel("Media Player\nVersion 1.0\n© Divya");
    aboutText->setStyleSheet("color:#cccccc;");

    aboutLayout->addWidget(aboutText);
    scrollLayout->addWidget(aboutCard);

    // FINAL
    scrollLayout->addStretch();

    scrollArea->setWidget(scrollContent);
    settingsMainLayout->addWidget(scrollArea);

    contentArea->addWidget(settingsPage);

    // --- Playback Bar ---
    QVBoxLayout *playbackBar = new QVBoxLayout;

    // First row: progress slider
    startTime = new QLabel("00:00:00");
    endTime   = new QLabel("00:00:00");

    progress = new QSlider(Qt::Horizontal);
    progress->setRange(0, 0);

    QHBoxLayout *progressRow = new QHBoxLayout;
    progressRow->addWidget(startTime);
    progressRow->addWidget(progress, 1);
    progressRow->addWidget(endTime);

    playbackBar->addLayout(progressRow);
    // Second row: controls layout
    QHBoxLayout *controlsLayout = new QHBoxLayout;

    // LEFT: metadata (cover + title)
    QHBoxLayout *metaLayout = new QHBoxLayout;
    coverLabel = new QLabel("🎵");
    coverLabel->setFixedSize(50, 50);
    coverLabel->setAlignment(Qt::AlignCenter);

    songTitle = new QLabel("No song playing");
    songTitle->setStyleSheet("font-size: 14px; color: white;");

    metaLayout->addWidget(coverLabel);
    metaLayout->addSpacing(10);
    metaLayout->addWidget(songTitle);

    controlsLayout->addLayout(metaLayout);
    controlsLayout->setAlignment(metaLayout, Qt::AlignLeft);

    // CENTER: playback buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout;

    repeatBtn  = new QPushButton("🔁");
    prevBtn    = new QPushButton("⏮");
    playBtn    = new QPushButton("▶");
    nextBtn    = new QPushButton("⏭");
    shuffleBtn = new QPushButton("🔀");

    repeatBtn->setFixedSize(40, 40);
    prevBtn->setFixedSize(40, 40);
    nextBtn->setFixedSize(40, 40);
    shuffleBtn->setFixedSize(40, 40);

    playBtn->setFixedSize(60, 60);
    playBtn->setStyleSheet(
        "QPushButton { background-color: #303030; color: #00aaff; "
        "font-size: 24px; border-radius: 30px; } "
        "QPushButton:hover { background-color: #505050; }"
        );

    buttonLayout->addWidget(repeatBtn);
    buttonLayout->addWidget(prevBtn);
    buttonLayout->addWidget(playBtn);
    buttonLayout->addWidget(nextBtn);
    buttonLayout->addWidget(shuffleBtn);

    controlsLayout->addLayout(buttonLayout);
    controlsLayout->setAlignment(buttonLayout, Qt::AlignCenter);

    // RIGHT: control panel
    QHBoxLayout *rightControls = new QHBoxLayout;
    rightControls->setSpacing(8);

    // Volume button
    volumeBtn = new QToolButton;
    volumeBtn->setText("🔊");
    volumeBtn->setPopupMode(QToolButton::InstantPopup);

    QMenu *volumeMenu = new QMenu(this);
    QWidget *volumeWidget = new QWidget;
    QHBoxLayout *volumeInnerLayout = new QHBoxLayout(volumeWidget);
    volumeInnerLayout->setContentsMargins(6, 6, 6, 6);

    QLabel *volumeText = new QLabel("Volume");
    volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);

    volumeInnerLayout->addWidget(volumeText);
    volumeInnerLayout->addWidget(volumeSlider);

    QWidgetAction *volumeAction = new QWidgetAction(this);
    volumeAction->setDefaultWidget(volumeWidget);
    volumeMenu->addAction(volumeAction);
    volumeBtn->setMenu(volumeMenu);

    // Full Screen button
    fullScreenBtn = new QToolButton;
    fullScreenBtn->setText("⛶");

    // Mini Player button
    miniPlayerBtn = new QToolButton;
    miniPlayerBtn->setText("🗗");

    rightControls->addWidget(volumeBtn);
    rightControls->addWidget(fullScreenBtn);
    rightControls->addWidget(miniPlayerBtn);

    controlsLayout->addLayout(rightControls);
    controlsLayout->setAlignment(rightControls, Qt::AlignRight);
         // ✅ playback bar at bottom
    playbackBar->addLayout(controlsLayout);   // ✅ THIS LINE FIXES EVERYTHING
    mainLayout->addLayout(topLayout, 1);      // sidebar + content at top
    mainLayout->addLayout(playbackBar);       // ✅ playback bar at bottom


    setCentralWidget(central);               // VERY IMPORTANT


}




void MainWindow::setupConnections()
{


    // Play/Pause toggle
    connect(playBtn, &QPushButton::clicked, this, [=]() {
        if (player->playbackState() == QMediaPlayer::PlayingState) {
            player->pause();
        } else {
            player->play();
        }
    });

    // Update button text when state changes
    connect(player, &QMediaPlayer::playbackStateChanged, this, [=](QMediaPlayer::PlaybackState state) {
        if (state == QMediaPlayer::PlayingState) {
            playBtn->setText("⏸");
        } else {
            playBtn->setText("▶");
        }
    });

    // Progress + time labels
    connect(player, &QMediaPlayer::positionChanged, this, [=](qint64 pos) {
        progress->setValue(static_cast<int>(pos));
        QTime t(0,0);
        startTime->setText(t.addMSecs(pos).toString("mm:ss"));
    });

    connect(player, &QMediaPlayer::durationChanged, this, [=](qint64 dur) {
        progress->setRange(0, static_cast<int>(dur));
        QTime t(0,0);
        endTime->setText(t.addMSecs(dur).toString("mm:ss"));
    });

    connect(progress, &QSlider::sliderMoved, this, [=](int pos) {
        player->setPosition(pos);
    });

    // Volume slider connection
    connect(volumeSlider, &QSlider::valueChanged, this, [=](int val) {
        if (audioOutput) {
            audioOutput->setVolume(val / 100.0);
        }
        if (val == 0) volumeBtn->setText("🔇");
        else if (val < 50) volumeBtn->setText("🔉");
        else volumeBtn->setText("🔊");
    });


    // File open
    connect(openFilesAction, &QAction::triggered, this, [=]() {
        QStringList files = QFileDialog::getOpenFileNames(this, "Open Audio Files", QString(),
                                                          "Audio Files (*.mp3 *.wav *.flac)");
        if (!files.isEmpty()) {
            playlist.append(files);
            saveLibrary();
            currentIndex = playlist.size() - files.size(); // first of new files

            // Update Music Library UI
            for (const QString &file : std::as_const(files)) {
                QFileInfo info(file);
                QListWidgetItem *item = new QListWidgetItem(info.fileName());
                item->setData(Qt::UserRole, file);  // store full path
                libraryList->addItem(item);  // show only file name
            }

            playCurrent();
        }
    });




    // Folder open
    connect(openFolderAction, &QAction::triggered, this, [=]() {
        QString folder = QFileDialog::getExistingDirectory(this, "Select Folder");
        if (!folder.isEmpty()) {
            QDir dir(folder);
            QStringList files = dir.entryList(QStringList() << "*.mp3" << "*.wav" << "*.flac",
                                              QDir::Files);

            if (!files.isEmpty()) {
                QStringList fullPaths;
                for (const QString &file : std::as_const(files)) {
                    QString fullPath = dir.absoluteFilePath(file);
                    fullPaths.append(fullPath);

                    // Update Music Library UI
                    QListWidgetItem *item = new QListWidgetItem(file);
                    item->setData(Qt::UserRole, fullPath);
                    libraryList->addItem(item);  // file is already just the name
                }

                playlist.append(fullPaths);
                currentIndex = playlist.size() - fullPaths.size(); // first of new files
                playCurrent();
            } else {
                songTitle->setText("No audio files found in folder");
            }
        }
    });
    //url open
    connect(openUrlAction, &QAction::triggered, this, [=]() {
        bool ok;
        QString url = QInputDialog::getText(this, "Open URL",
                                            "Enter audio stream URL:",
                                            QLineEdit::Normal, "", &ok);

        if (!ok || url.isEmpty())
            return;

        QUrl mediaUrl(url);

        if (!mediaUrl.isValid()) {
            songTitle->setText("Invalid URL");
            return;
        }

        player->setSource(mediaUrl);
        player->play();

        playlist.append(url);              // optional
        currentIndex = playlist.size() - 1;

        songTitle->setText("Streaming: " + url);
    });

    // Click on Music Library item → play song
    connect(libraryList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {
        QString path = item->data(Qt::UserRole).toString();

        for (int i = 0; i < playlist.size(); i++) {
            if (playlist[i] == path) {
                currentIndex = i;
                playCurrent();
                break;
            }
        }
    });



// nxt btn
    connect(nextBtn, &QPushButton::clicked, this, [=]() {

        if (playlist.isEmpty()) return;

        if (isShuffle) {
            currentIndex = QRandomGenerator::global()->bounded(playlist.size());
        }
        else {
            currentIndex++;

            if (currentIndex >= playlist.size()) {
                if (isRepeat) currentIndex = 0;
                else {
                    currentIndex = playlist.size() - 1;
                    return;
                }
            }
        }

        playCurrent();
    });
//prev btn
    connect(prevBtn, &QPushButton::clicked, this, [=]() {

        if (playlist.isEmpty()) return;

        if (isShuffle) {
            currentIndex = QRandomGenerator::global()->bounded(playlist.size());
        }
        else {
            currentIndex--;

            if (currentIndex < 0) {
                if (isRepeat) currentIndex = playlist.size() - 1;
                else {
                    currentIndex = 0;
                    return;
                }
            }
        }

        playCurrent();
    });
//repeat btn
    connect(player, &QMediaPlayer::mediaStatusChanged, this,
            [=](QMediaPlayer::MediaStatus status) {

                if (status == QMediaPlayer::EndOfMedia) {

                    if (playlist.isEmpty()) return;

                    if (isShuffle) {
                        int newIndex;
                        do {
                            newIndex = QRandomGenerator::global()->bounded(playlist.size());
                        } while (newIndex == currentIndex && playlist.size() > 1);

                        currentIndex = newIndex;
                    }
                    else {
                        currentIndex++;

                        if (currentIndex >= playlist.size()) {
                            if (isRepeat) currentIndex = 0;
                            else return; // stop if no repeat
                        }
                    }

                    playCurrent();
                }
            });
    // Sidebar navigation → switch stacked pages
    connect(sidebar, &QListWidget::currentRowChanged, this, [=](int row) {

        if (row == 0) contentArea->setCurrentIndex(0); // Home
        else if (row == 1) contentArea->setCurrentIndex(1); // Library
        else if (row == 2) contentArea->setCurrentIndex(2); // Queue
        else if (row == 3) contentArea->setCurrentIndex(3); // Playlist
        else if (row == 5) contentArea->setCurrentIndex(4); // ✅ Settings
    });


    // Full Screen toggle
    connect(fullScreenBtn, &QToolButton::clicked, this, [=]() {
        if (isFullScreen()) showNormal();
        else showFullScreen();
    });

    // Mini Player toggle


    connect(miniPlayerBtn, &QToolButton::clicked, this, [=]() {

        isMiniPlayer = !isMiniPlayer;

        if (isMiniPlayer) {
            // 👉 Enter mini player

            sidebar->setVisible(false);
            contentArea->setVisible(false);

            // Hide extra buttons
            repeatBtn->setVisible(false);
            shuffleBtn->setVisible(false);

            // Compact size
            resize(400, 120);

            // Smart bottom-right position
            QRect screen = QApplication::primaryScreen()->geometry();
            move(screen.width() - 420, screen.height() - 180);

            // Stay on top
            setWindowFlag(Qt::WindowStaysOnTopHint, true);
            show();
        }
        else {
            // 👉 Back to normal

            sidebar->setVisible(true);
            contentArea->setVisible(true);

            repeatBtn->setVisible(true);
            shuffleBtn->setVisible(true);

            resize(900, 600);

            setWindowFlag(Qt::WindowStaysOnTopHint, false);
            show();
        }
    });


    // Add selected song from Music Library to Playlists
    connect(addToPlaylistBtn, &QPushButton::clicked, this, [=]() {
        QListWidgetItem *selectedItem = libraryList->currentItem();
        if (selectedItem) {
            QString songName = selectedItem->text();

            // Optional: avoid duplicates
            bool exists = false;
            QString path = selectedItem->data(Qt::UserRole).toString();

            for (int i = 0; i < playlistList->count(); ++i) {
                if (playlistList->item(i)->data(Qt::UserRole).toString() == path) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                QListWidgetItem *newItem = new QListWidgetItem(songName);
                newItem->setData(Qt::UserRole, selectedItem->data(Qt::UserRole)); // copy full path
                playlistList->addItem(newItem);
                customPlaylist.append(path);
                if (!playlist.contains(path)) {
                    playlist.append(path);
                }
                savePlaylist();                // show only file name
            }
        }
    });
    // Click on Playlists item → play song
    connect(playlistList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {

        QString path = item->data(Qt::UserRole).toString();  // ✅ get full path

        for (int i = 0; i < playlist.size(); ++i) {
            if (playlist[i] == path) {
                currentIndex = i;
                playCurrent();
                break;
            }
        }
    });
    // Shuffle toggle
    connect(shuffleBtn, &QPushButton::clicked, this, [=]() {
        isShuffle = !isShuffle;

        // Visual feedback
        shuffleBtn->setStyleSheet(isShuffle ?
                                      "background-color:#00aaff;" : "");
    });

    // Repeat toggle
    connect(repeatBtn, &QPushButton::clicked, this, [=]() {
        isRepeat = !isRepeat;

        // Visual feedback
        repeatBtn->setStyleSheet(isRepeat ?
                                     "background-color:#00aaff;" : "");
    });
    connect(queueList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {

        QString path = item->data(Qt::UserRole).toString();

        for (int i = 0; i < playlist.size(); ++i) {
            if (playlist[i] == path) {
                currentIndex = i;
                playCurrent();
                break;
            }
        }
    });

    connect(addMusicFolderBtn, &QPushButton::clicked, this, [=]() {

        QString folder = QFileDialog::getExistingDirectory(this, "Select Folder");

        if (folder.isEmpty()) return;

        QDir dir(folder);
        QStringList files = dir.entryList(QStringList() << "*.mp3", QDir::Files);

        for (const QString &file : files) {
            QString fullPath = dir.absoluteFilePath(file);

            if (!playlist.contains(fullPath)) {
                playlist.append(fullPath);

                QFileInfo info(fullPath);
                QListWidgetItem *item = new QListWidgetItem(info.fileName());
                item->setData(Qt::UserRole, fullPath);

                libraryList->addItem(item);
            }
        }

        // 🔥 ADD UI ROW IN SETTINGS PAGE
        QWidget *rowWidget = new QWidget;
        QHBoxLayout *rowLayout = new QHBoxLayout(rowWidget);

        QLabel *pathLabel = new QLabel(folder);
        pathLabel->setProperty("fullPath", folder);

        QPushButton *removeBtn = new QPushButton("✖");
        removeBtn->setFixedSize(25,25);

        rowLayout->addWidget(pathLabel);
        rowLayout->addStretch();
        rowLayout->addWidget(removeBtn);

        // ⚠️ IMPORTANT → this must exist in setupUI scope
        folderLayout->addWidget(rowWidget);

        // REMOVE LOGIC
        connect(removeBtn, &QPushButton::clicked, this, [=]() {
            rowWidget->deleteLater();
        });

        saveLibrary();
    });
    // refresh library
    connect(refreshBtn, &QPushButton::clicked, this, [=]() {

        libraryList->clear();
        playlist.clear();

        loadLibrary();
    });

    // 🎨 THEME CHANGE
    connect(light, &QRadioButton::clicked, this, [=]() {
        qApp->setStyleSheet("background:#ffffff; color:black;");

        QSettings s("MusicPlayer","App");
        s.setValue("theme", "Light");
    });

    connect(dark, &QRadioButton::clicked, this, [=]() {
        qApp->setStyleSheet("background:#1e1e1e; color:white;");

        QSettings s("MusicPlayer","App");
        s.setValue("theme", "Dark");
    });

    connect(system, &QRadioButton::clicked, this, [=]() {
        qApp->setStyleSheet("");   // reset

        QSettings s("MusicPlayer","App");
        s.setValue("theme", "System");
    });

    // 🎨 ACCENT COLOR
    connect(zest, &QRadioButton::clicked, this, [=]() {

        QString color = "#ff8800";

        playBtn->setStyleSheet("background:" + color + "; border-radius:20px;");
        nextBtn->setStyleSheet("color:" + color);
        prevBtn->setStyleSheet("color:" + color);

        QSettings s("MusicPlayer","App");
        s.setValue("accent", "Zest");
    });

    connect(blue, &QRadioButton::clicked, this, [=]() {

        QString color = "#00aaff";

        playBtn->setStyleSheet("background:" + color + "; border-radius:20px;");
        nextBtn->setStyleSheet("color:" + color);
        prevBtn->setStyleSheet("color:" + color);

        QSettings s("MusicPlayer","App");
        s.setValue("accent", "Blue");
    });

    // ================= MEDIA INFO =================
    if (mediaToggle) {
        connect(mediaToggle, &QCheckBox::toggled, this, [=](bool enabled) {
            QSettings settings("MusicPlayer", "App");
            settings.setValue("fetchMetadata", enabled);
        });
    }

    // remember media
    connect(rememberCheck, &QCheckBox::toggled, this, [=](bool enabled) {

        QSettings settings("MusicPlayer", "App");
        settings.setValue("rememberMedia", enabled);
    });

    // --- Metadata handling ---
    connect(player, &QMediaPlayer::metaDataChanged, this, [=]() {
        if (!player) return;
        QMediaMetaData meta = player->metaData();

        QString title  = meta.stringValue(QMediaMetaData::Title);
        QStringList artists = meta.value(QMediaMetaData::ContributingArtist).toStringList();
        QString artist = artists.isEmpty() ? "" : artists.first();
        QString album  = meta.stringValue(QMediaMetaData::AlbumTitle);

        QString displayText;
        if (!title.isEmpty())  displayText += title;
        if (!artist.isEmpty()) displayText += " — " + artist;
        if (!album.isEmpty())  displayText += " [" + album + "]";

        if (displayText.isEmpty())
            displayText = "Unknown Track";

        songTitle->setText(displayText);

        // Cover art
        QVariant cover = meta.value(QMediaMetaData::CoverArtImage);
        if (cover.isValid() && cover.canConvert<QImage>()) {
            QImage coverImg = cover.value<QImage>();
            coverLabel->setPixmap(QPixmap::fromImage(coverImg).scaled(
                100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            coverLabel->setText("🎵");
        }
    });
}


void MainWindow::saveLibrary() {
    QFile file("library.txt");

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);

        for (const QString &song : playlist) {
            out << song << "\n";  // save full path
        }

        file.close();
    }
}

void MainWindow::loadLibrary() {
    QFile file("library.txt");

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);

        while (!in.atEnd()) {
            QString path = in.readLine();

            if (!path.isEmpty()) {
                playlist.append(path);

                QFileInfo info(path);

                QListWidgetItem *item = new QListWidgetItem(info.fileName());
                item->setData(Qt::UserRole, path);

                libraryList->addItem(item);
            }
        }

        file.close();
    }
}

void MainWindow::setupPlayer()
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);

    // Set initial volume to match slider
    audioOutput->setVolume(0.5);
}

void MainWindow::playCurrent() {

    // Safety check
    if (playlist.isEmpty()) return;

    if (currentIndex >= 0 && currentIndex < playlist.size()) {

        QString source = playlist[currentIndex];
        QUrl url(source);

        // Handle URL vs local file
        if (url.isValid() && source.startsWith("http")) {
            player->setSource(url);
        }
        else if (QFileInfo::exists(source)) {
            player->setSource(QUrl::fromLocalFile(source));
        }
        else {
            songTitle->setText("Invalid file");
            return;
        }

        player->play();

        // ✅ Highlight in Music Library
        if (libraryList && currentIndex < libraryList->count()) {
            libraryList->setCurrentRow(currentIndex);
        }

        // ✅ Highlight in Playlist
        for (int i = 0; i < playlistList->count(); ++i) {
            if (playlistList->item(i)->data(Qt::UserRole).toString() == source) {
                playlistList->setCurrentRow(i);
                break;
            }
        }

        // 🔥 UPDATE PLAY QUEUE
        if (queueList) {
            queueList->clear();

            // Show current song at top
            QFileInfo currentInfo(source);
            QListWidgetItem *currentItem =
                new QListWidgetItem("▶ " + currentInfo.fileName());
            currentItem->setFlags(Qt::NoItemFlags); // not clickable
            queueList->addItem(currentItem);

            // Show upcoming songs
            for (int i = currentIndex + 1; i < playlist.size(); ++i) {
                QFileInfo info(playlist[i]);

                QListWidgetItem *item =
                    new QListWidgetItem(info.fileName());
                item->setData(Qt::UserRole, playlist[i]);

                queueList->addItem(item);
            }
        }
    }
}
void MainWindow::savePlaylist() {
    QFile file("playlist.txt");

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);

    for (const QString &path : customPlaylist) {
        out << path << "\n";
    }

    file.close();
}

void MainWindow::loadPlaylist() {
    QFile file("playlist.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    while (!in.atEnd()) {
        QString path = in.readLine();

        if (!path.isEmpty()) {
            QFileInfo info(path);

            QListWidgetItem *item = new QListWidgetItem(info.fileName());
            item->setData(Qt::UserRole, path);

            playlistList->addItem(item);
            customPlaylist.append(path);
        }
    }

    file.close();
}

void MainWindow::updateQueue() {

    if (!queueList) return;

    queueList->clear();

    // show upcoming songs
    for (int i = currentIndex + 1; i < playlist.size(); i++) {

        QFileInfo info(playlist[i]);

        QListWidgetItem *item = new QListWidgetItem(info.fileName());
        item->setData(Qt::UserRole, playlist[i]);

        queueList->addItem(item);
    }
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 🟢 1. Setup UI
    setupUI();

    // 🟢 2. Setup Player
    setupPlayer();

    // 🟢 3. Setup Connections
    setupConnections();

    // 🟢 4. Load stored data
    loadLibrary();
    loadPlaylist();

    // 🟢 5. Load Settings
    QSettings settings("MusicPlayer", "App");

    // 🎵 Volume
    int vol = settings.value("volume", 50).toInt();
    if (volumeSlider) volumeSlider->setValue(vol);
    if (audioOutput) audioOutput->setVolume(vol / 100.0);

    // 🔁 Remember last media
    bool remember = settings.value("rememberMedia", true).toBool();
    if (remember) {
        currentIndex = settings.value("lastIndex", -1).toInt();
    }
    QString theme = settings.value("theme", "System").toString();
    QString accent = settings.value("accent", "Zest").toString();
    // 🎨 Theme radio sync
    if (theme == "Dark") dark->setChecked(true);
    else if (theme == "Light") light->setChecked(true);
    else system->setChecked(true);

    // 🎨 Accent sync
    if (accent == "Blue") blue->setChecked(true);
    else zest->setChecked(true);

    // 📦 Media toggle
    bool meta = settings.value("fetchMetadata", true).toBool();
    if (mediaToggle) mediaToggle->setChecked(meta);

    // ▶ Auto play last song (optional)
    bool autoPlay = settings.value("autoPlay", false).toBool();

    if (autoPlay &&
        currentIndex >= 0 &&
        currentIndex < playlist.size()) {

        playCurrent();
    }
}

MainWindow::~MainWindow()
{
        // No manual cleanup required.
        // Qt will automatically delete child widgets and objects.
}

