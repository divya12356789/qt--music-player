#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMediaMetaData>
#include <QListWidget>
#include <QStackedWidget>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QComboBox>
#include <QCheckBox>
#include <QRadioButton>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <QFileDialog>
#include <QDir>
#include <QSettings>
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    // Core player objects
    QMediaPlayer *player;
    QAudioOutput *audioOutput;

    // Sidebar + content
    QListWidget *sidebar;
    QStackedWidget *contentArea;

    // Playback bar widgets
    QSlider *progress;
    QLabel *startTime;
    QLabel *endTime;
    QLabel *songTitle;
    QPushButton *playBtn;
    QPushButton *prevBtn;
    QPushButton *nextBtn;
    QPushButton *repeatBtn;
    QPushButton *shuffleBtn;
    // Settings widgets
    QRadioButton *light;
    QRadioButton *dark;
    QRadioButton *system;
    QRadioButton *zest;
    QRadioButton *blue;
    QPushButton *addMusicFolderBtn;
    QPushButton *refreshBtn;
    QComboBox *themeCombo;
    QComboBox *colorCombo;
    QCheckBox *rememberCheck;
    QCheckBox *mediaToggle;
    QAction *openFilesAction;
    QAction *openFolderAction;
    QAction *openUrlAction;
    QAction *fullScreenAction;
    QStringList playlist;   // stores file paths
    int currentIndex = -1;  // tracks current song
    void playCurrent();  // helper function
    //right-side control panel
    QToolButton *volumeBtn;
    QToolButton *fullScreenBtn;
    QToolButton *miniPlayerBtn;
    QSlider *volumeSlider;
    bool isShuffle = false;
    bool isRepeat = false;
    bool isMiniPlayer = false;
    bool autoPlay = false;
    // File loading UI
    QPushButton *openFilesBtn;
    QLabel *coverLabel;
    QVBoxLayout *folderLayout;


    QWidget *homePage;
    QWidget *libraryPage;
    QWidget *queuePage;
    QWidget *playlistsPage;
    QListWidget *playlistList;
    QPushButton *addToPlaylistBtn;
    QListWidget *libraryList;
    QStringList customPlaylist;
    QListWidget *queueList;

    // Modular setup functions
    void setupUI();
    void setupPlayer();
    void setupConnections();
    void saveLibrary();
    void loadLibrary();
    void savePlaylist();
    void loadPlaylist();
    void updateQueue();
};

#endif // MAINWINDOW_H
