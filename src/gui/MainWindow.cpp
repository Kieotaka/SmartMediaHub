
#include "gui/MainWindow.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_File_Chooser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/fl_ask.H>

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <utility>

#include "core/MediaFile.h"

namespace
{
    std::string toLower(std::string value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(
                    std::tolower(character));
            });

        return value;
    }

    bool isPhotoExtension(const std::string &extension)
    {
        const std::string ext = toLower(extension);

        return ext == ".jpg" || ext == ".jpeg" ||
               ext == ".png" || ext == ".bmp" ||
               ext == ".gif" || ext == ".webp" ||
               ext == ".tif" || ext == ".tiff";
    }

    bool isAudioExtension(const std::string &extension)
    {
        const std::string ext = toLower(extension);

        return ext == ".mp3" || ext == ".wav" ||
               ext == ".flac" || ext == ".ogg" ||
               ext == ".aac" || ext == ".m4a" ||
               ext == ".wma";
    }

    bool isVideoExtension(const std::string &extension)
    {
        const std::string ext = toLower(extension);

        return ext == ".mp4" || ext == ".avi" ||
               ext == ".mkv" || ext == ".mov" ||
               ext == ".wmv" || ext == ".webm" ||
               ext == ".mpeg" || ext == ".mpg";
    }

    const char *getMediaType(const std::string &extension)
    {
        if (isPhotoExtension(extension))
            return "Photo";

        if (isAudioExtension(extension))
            return "Audio";

        if (isVideoExtension(extension))
            return "Video";

        return "Other";
    }
}

// ==================================================
// Constructor
// ==================================================

MainWindow::MainWindow()
    : window_(nullptr),
      content_(nullptr),
      status_(nullptr),

      mediaPanel_(nullptr),
      mediaBrowser_(nullptr),
      searchInput_(nullptr),
      sortChoice_(nullptr),

      audioControlsPanel_(nullptr),
      currentTrackLabel_(nullptr),
      playButton_(nullptr),
      pauseButton_(nullptr),
      resumeButton_(nullptr),
      stopButton_(nullptr),

      videoControlsPanel_(nullptr),
      currentVideoLabel_(nullptr),
      videoPlayButton_(nullptr),
      videoPauseButton_(nullptr),
      videoResumeButton_(nullptr),
      videoStopButton_(nullptr),

      playlistPanel_(nullptr),
      playlistBrowser_(nullptr),
      playlistLibraryBrowser_(nullptr),
      playlistItemsBrowser_(nullptr),

      playlistPlayButton_(nullptr),
      playlistPreviousButton_(nullptr),
      playlistNextButton_(nullptr),

      activeSection_("All Media")
{
    window_ = new Fl_Window(
        1100, 700, "Smart Media Hub");

    window_->begin();

    // --------------------------------------------------
    // Header
    // --------------------------------------------------

    Fl_Box *header = new Fl_Box(
        0, 0, 1100, 75, "SMART MEDIA HUB");

    header->box(FL_FLAT_BOX);
    header->color(0x26354B00);
    header->labelcolor(FL_WHITE);
    header->labelfont(FL_BOLD);
    header->labelsize(25);

    // --------------------------------------------------
    // Sidebar
    // --------------------------------------------------

    Fl_Group *sidebar = new Fl_Group(
        0, 75, 220, 565);

    sidebar->box(FL_FLAT_BOX);
    sidebar->color(0xE8EDF300);

    const char *sections[] = {
        "All Media",
        "Photos",
        "Music",
        "Videos",
        "Playlists"};

    for (int i = 0; i < 5; ++i)
    {
        Fl_Button *button = new Fl_Button(
            15,
            105 + i * 57,
            190,
            45,
            sections[i]);

        button->callback(onNavigation, this);
    }

    sidebar->end();

    // --------------------------------------------------
    // Welcome content
    // --------------------------------------------------

    content_ = new Fl_Box(
        245, 100, 830, 500,
        "Welcome to Smart Media Hub!\n\n"
        "Manage your photos, music and videos\n"
        "in one place.");

    content_->box(FL_FLAT_BOX);
    content_->color(FL_WHITE);
    content_->labelsize(22);
    content_->align(
        FL_ALIGN_CENTER | FL_ALIGN_INSIDE);

    // ==================================================
    // Media panel
    // ==================================================

    mediaPanel_ = new Fl_Group(
        245, 95, 835, 525);

    mediaPanel_->begin();

    Fl_Box *mediaTitle = new Fl_Box(
        260, 100, 800, 45, "ALL MEDIA");

    mediaTitle->labelsize(23);
    mediaTitle->labelfont(FL_BOLD);
    mediaTitle->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    Fl_Box *mediaDescription = new Fl_Box(
        260, 145, 800, 30,
        "Your photos, music and videos");

    mediaDescription->labelsize(14);
    mediaDescription->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    // Search

    searchInput_ = new Fl_Input(
        260, 185, 480, 35, "Search:");

    searchInput_->align(FL_ALIGN_LEFT);
    searchInput_->callback(onSearchChanged, this);

    // Sorting

    sortChoice_ = new Fl_Choice(
        770, 185, 290, 35, "Sort:");

    sortChoice_->align(FL_ALIGN_LEFT);

    sortChoice_->add("Name (A-Z)");
    sortChoice_->add("Name (Z-A)");
    sortChoice_->add("Size (smallest first)");
    sortChoice_->add("Size (largest first)");
    sortChoice_->add("Type");

    sortChoice_->value(0);
    sortChoice_->callback(onSortChanged, this);

    // Media browser

    mediaBrowser_ = new Fl_Browser(
        260, 235, 800, 245);

    mediaBrowser_->type(FL_HOLD_BROWSER);
    mediaBrowser_->textsize(14);

    // Library actions

    Fl_Button *addMediaButton = new Fl_Button(
        260, 490, 240, 40, "Add media");

    Fl_Button *refreshMediaButton = new Fl_Button(
        520, 490, 240, 40, "Refresh library");

    Fl_Button *deleteMediaButton = new Fl_Button(
        780, 490, 280, 40, "Remove from library");

    addMediaButton->callback(onAddMedia, this);
    refreshMediaButton->callback(onRefreshMedia, this);
    deleteMediaButton->callback(onDeleteMedia, this);

    // ==================================================
    // Audio player controls
    // ==================================================

    audioControlsPanel_ = new Fl_Group(
        260, 535, 800, 70);

    audioControlsPanel_->begin();

    currentTrackLabel_ = new Fl_Box(
        260, 535, 800, 22,
        "No track selected");

    currentTrackLabel_->labelsize(13);
    currentTrackLabel_->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    playButton_ = new Fl_Button(
        260, 560, 185, 38, "Play");

    pauseButton_ = new Fl_Button(
        455, 560, 185, 38, "Pause");

    resumeButton_ = new Fl_Button(
        650, 560, 185, 38, "Resume");

    stopButton_ = new Fl_Button(
        845, 560, 215, 38, "Stop");

    playButton_->callback(onPlay, this);
    pauseButton_->callback(onPause, this);
    resumeButton_->callback(onResume, this);
    stopButton_->callback(onStop, this);

    audioControlsPanel_->end();
    audioControlsPanel_->hide();

    // ==================================================
    // Video player controls
    // ==================================================

    videoControlsPanel_ = new Fl_Group(
        260, 535, 800, 70);

    videoControlsPanel_->begin();

    currentVideoLabel_ = new Fl_Box(
        260, 535, 800, 22,
        "No video selected");

    currentVideoLabel_->labelsize(13);
    currentVideoLabel_->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    videoPlayButton_ = new Fl_Button(
        260, 560, 185, 38, "Play");

    videoPauseButton_ = new Fl_Button(
        455, 560, 185, 38, "Pause");

    videoResumeButton_ = new Fl_Button(
        650, 560, 185, 38, "Resume");

    videoStopButton_ = new Fl_Button(
        845, 560, 215, 38, "Stop");

    videoPlayButton_->callback(onVideoPlay, this);
    videoPauseButton_->callback(onVideoPause, this);
    videoResumeButton_->callback(onVideoResume, this);
    videoStopButton_->callback(onVideoStop, this);

    videoControlsPanel_->end();
    videoControlsPanel_->hide();

    mediaPanel_->end();
    mediaPanel_->hide();

    // ==================================================
    // Playlist panel
    // ==================================================

    playlistPanel_ = new Fl_Group(
        245, 95, 835, 525);

    playlistPanel_->begin();

    Fl_Box *playlistTitle = new Fl_Box(
        260, 100, 800, 40, "PLAYLISTS");

    playlistTitle->labelsize(23);
    playlistTitle->labelfont(FL_BOLD);
    playlistTitle->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    // Playlists list

    Fl_Box *playlistsLabel = new Fl_Box(
        260, 145, 230, 25, "Your playlists");

    playlistsLabel->labelfont(FL_BOLD);
    playlistsLabel->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    playlistBrowser_ = new Fl_Browser(
        260, 175, 230, 300);

    playlistBrowser_->type(FL_HOLD_BROWSER);
    playlistBrowser_->textsize(13);
    playlistBrowser_->callback(onPlaylistSelected, this);

    // Available media

    Fl_Box *libraryLabel = new Fl_Box(
        505, 145, 250, 25, "Media library");

    libraryLabel->labelfont(FL_BOLD);
    libraryLabel->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    playlistLibraryBrowser_ = new Fl_Browser(
        505, 175, 250, 300);

    playlistLibraryBrowser_->type(FL_HOLD_BROWSER);
    playlistLibraryBrowser_->textsize(12);

    // Playlist contents

    Fl_Box *itemsLabel = new Fl_Box(
        770, 145, 290, 25, "Playlist contents");

    itemsLabel->labelfont(FL_BOLD);
    itemsLabel->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    playlistItemsBrowser_ = new Fl_Browser(
        770, 175, 290, 300);

    playlistItemsBrowser_->type(FL_HOLD_BROWSER);
    playlistItemsBrowser_->textsize(12);

    // Playlist management buttons

    Fl_Button *createPlaylistButton = new Fl_Button(
        260, 495, 230, 40, "Create playlist");

    Fl_Button *deletePlaylistButton = new Fl_Button(
        260, 545, 230, 40, "Delete playlist");

    Fl_Button *addToPlaylistButton = new Fl_Button(
        505, 495, 250, 40, "Add selected media");

    Fl_Button *refreshPlaylistsButton = new Fl_Button(
        505, 545, 250, 40, "Refresh");

    Fl_Button *removeFromPlaylistButton = new Fl_Button(
        770, 495, 290, 40, "Remove from playlist");

    createPlaylistButton->callback(onCreatePlaylist, this);
    deletePlaylistButton->callback(onDeletePlaylist, this);
    addToPlaylistButton->callback(onAddToPlaylist, this);
    refreshPlaylistsButton->callback(onRefreshPlaylists, this);
    removeFromPlaylistButton->callback(onRemoveFromPlaylist, this);

    // Playlist playback buttons

    playlistPlayButton_ = new Fl_Button(
        770, 545, 90, 40, "Play");

    playlistPreviousButton_ = new Fl_Button(
        870, 545, 90, 40, "Previous");

    playlistNextButton_ = new Fl_Button(
        970, 545, 90, 40, "Next");

    playlistPlayButton_->callback(
        onPlayPlaylistTrack, this);

    playlistPreviousButton_->callback(
        onPreviousPlaylistTrack, this);

    playlistNextButton_->callback(
        onNextPlaylistTrack, this);

    playlistPanel_->end();
    playlistPanel_->hide();

    // ==================================================
    // Status bar
    // ==================================================

    status_ = new Fl_Box(
        0, 640, 1100, 60,
        "Application is ready");

    status_->box(FL_FLAT_BOX);
    status_->color(0xDCE3EC00);
    status_->labelsize(14);
    status_->align(
        FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    window_->end();
    window_->resizable(window_);

    // ==================================================
    // Database connection
    // ==================================================

    const char *connectionString =
        std::getenv("SMH_DB_CONNECTION");

    if (connectionString == nullptr ||
        std::string(connectionString).empty())
    {
        updateStatus(
            "Database connection is not configured. "
            "Set SMH_DB_CONNECTION.");
    }
    else
    {
        try
        {
            database_ = std::make_unique<Database>(
                connectionString);

            mediaRepository_ =
                std::make_unique<MediaRepository>(
                    *database_);

            playlistRepository_ =
                std::make_unique<PlaylistRepository>(
                    *database_);

            updateStatus(
                "Connected to PostgreSQL database.");

            showSection("All Media");
        }
        catch (const std::exception &error)
        {
            playlistRepository_.reset();
            mediaRepository_.reset();
            database_.reset();

            const std::string message =
                std::string("Database connection failed: ") +
                error.what();

            updateStatus(message.c_str());
        }
    }
}

// ==================================================
// Destructor
// ==================================================

MainWindow::~MainWindow()
{
    Fl::remove_timeout(
        onVideoPlaybackPoll, this);

    stopVideoPlayback();

    audioPlayer_.shutdown();

    delete window_;
}

// ==================================================
// Navigation
// ==================================================

void MainWindow::onNavigation(
    Fl_Widget *widget,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->showSection(widget->label());
}

void MainWindow::showSection(const char *section)
{
    if (section == nullptr)
        return;

    activeSection_ = section;

    content_->hide();
    mediaPanel_->hide();
    playlistPanel_->hide();

    audioControlsPanel_->hide();
    videoControlsPanel_->hide();

    if (activeSection_ == "Playlists")
    {
        playlistPanel_->show();

        refreshPlaylistList();

        updateStatus("Playlist management");
    }
    else if (
        activeSection_ == "All Media" ||
        activeSection_ == "Photos" ||
        activeSection_ == "Music" ||
        activeSection_ == "Videos")
    {
        mediaPanel_->show();

        if (activeSection_ == "Music")
            audioControlsPanel_->show();

        if (activeSection_ == "Videos")
            videoControlsPanel_->show();

        refreshMediaList();
    }
    else
    {
        content_->copy_label(
            "Welcome to Smart Media Hub!");

        content_->show();
    }

    window_->redraw();
}

// ==================================================
// Section filtering
// ==================================================

bool MainWindow::matchesCurrentFilter(
    const MediaRecord &record) const
{
    const std::string extension =
        record.file.getExtension();

    if (activeSection_ == "All Media")
        return true;

    if (activeSection_ == "Photos")
        return isPhotoExtension(extension);

    if (activeSection_ == "Music")
        return isAudioExtension(extension);

    if (activeSection_ == "Videos")
        return isVideoExtension(extension);

    return false;
}

// ==================================================
// Search filtering
// ==================================================

bool MainWindow::matchesSearch(
    const MediaRecord &record) const
{
    if (searchInput_ == nullptr)
        return true;

    const char *inputValue = searchInput_->value();

    if (inputValue == nullptr ||
        std::string(inputValue).empty())
    {
        return true;
    }

    const std::string query =
        toLower(inputValue);

    const std::string fileName =
        toLower(record.file.getName());

    return fileName.find(query) != std::string::npos;
}

void MainWindow::onSearchChanged(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->refreshMediaList();
}

void MainWindow::onSortChanged(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->refreshMediaList();
}

// ==================================================
// Audio player
// ==================================================

void MainWindow::onPlay(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->playSelectedTrack();
}

void MainWindow::playSelectedTrack()
{
    if (activeSection_ != "Music")
    {
        updateStatus(
            "Open the Music section to play audio.");
        return;
    }

    const int selected =
        mediaBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mediaRecords_.size())
    {
        updateStatus(
            "Select a music file first.");
        return;
    }

    const MediaRecord &record =
        mediaRecords_.at(
            static_cast<std::size_t>(selected - 1));

    if (!isAudioExtension(record.file.getExtension()))
    {
        updateStatus(
            "The selected file is not an audio file.");
        return;
    }

    const std::string filePath =
        record.file.getPath();

    try
    {
        if (!std::filesystem::exists(filePath) ||
            !std::filesystem::is_regular_file(filePath))
        {
            updateStatus(
                "Audio file does not exist on disk.");
            return;
        }

        if (!audioPlayer_.isInitialized())
        {
            if (!audioPlayer_.initialize())
            {
                const std::string message =
                    "Audio initialization failed: " +
                    audioPlayer_.getLastError();

                updateStatus(message.c_str());
                return;
            }
        }

        if (!audioPlayer_.load(filePath))
        {
            const std::string message =
                "Failed to load audio: " +
                audioPlayer_.getLastError();

            updateStatus(message.c_str());
            return;
        }

        if (!audioPlayer_.play())
        {
            const std::string message =
                "Playback failed: " +
                audioPlayer_.getLastError();

            updateStatus(message.c_str());
            return;
        }

        const std::string label =
            "Now playing: " + record.file.getName();

        currentTrackLabel_->copy_label(label.c_str());
        currentTrackLabel_->redraw();

        const std::string message =
            "Playing: " + record.file.getName();

        updateStatus(message.c_str());
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Audio playback error: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

void MainWindow::onPause(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->audioPlayer_.isInitialized())
    {
        mainWindow->updateStatus(
            "No audio is currently loaded.");
        return;
    }

    if (!mainWindow->audioPlayer_.isPlaying())
    {
        mainWindow->updateStatus(
            "Audio is not currently playing.");
        return;
    }

    mainWindow->audioPlayer_.pause();

    mainWindow->updateStatus(
        "Playback paused.");
}

void MainWindow::onResume(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->audioPlayer_.isInitialized() ||
        !mainWindow->audioPlayer_.isPaused())
    {
        mainWindow->updateStatus(
            "There is no paused track to resume.");
        return;
    }

    mainWindow->audioPlayer_.resume();

    mainWindow->updateStatus(
        "Playback resumed.");
}

void MainWindow::onStop(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->audioPlayer_.isInitialized())
    {
        mainWindow->updateStatus(
            "No audio is currently loaded.");
        return;
    }

    mainWindow->audioPlayer_.stop();

    mainWindow->currentTrackLabel_->copy_label(
        "Playback stopped");

    mainWindow->currentTrackLabel_->redraw();

    mainWindow->updateStatus(
        "Playback stopped.");
}

// ==================================================
// Video player
// ==================================================

void MainWindow::onVideoPlay(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->playSelectedVideo();
}

void MainWindow::playSelectedVideo()
{
    if (activeSection_ != "Videos")
    {
        updateStatus(
            "Open the Videos section to play video.");
        return;
    }

    const int selected =
        mediaBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mediaRecords_.size())
    {
        updateStatus(
            "Select a video file first.");
        return;
    }

    const MediaRecord &record =
        mediaRecords_.at(
            static_cast<std::size_t>(selected - 1));

    if (!isVideoExtension(record.file.getExtension()))
    {
        updateStatus(
            "The selected file is not a video.");
        return;
    }

    const std::string filePath =
        record.file.getPath();

    try
    {
        if (!std::filesystem::exists(filePath) ||
            !std::filesystem::is_regular_file(filePath))
        {
            updateStatus(
                "Video file does not exist on disk.");
            return;
        }

        // Stop previous playback before starting another.
        stopVideoPlayback();

        currentVideoLabel_->copy_label(
            ("Opening: " + record.file.getName()).c_str());

        currentVideoLabel_->redraw();

        {
            std::lock_guard<std::mutex> lock(
                videoMessageMutex_);

            videoWorkerMessage_.clear();
        }

        videoThreadRunning_ = true;

        try
        {
            videoThread_ = std::thread(
                [this, filePath]()
                {
                    std::string resultMessage;

                    try
                    {
                        if (!videoPlayer_.initialize())
                        {
                            resultMessage =
                                "Video initialization failed: " +
                                videoPlayer_.getLastError();
                        }
                        else if (!videoPlayer_.open(filePath))
                        {
                            resultMessage =
                                "Could not open video: " +
                                videoPlayer_.getLastError();
                        }
                        else
                        {
                            if (videoPlayer_.play())
                            {
                                resultMessage =
                                    "Video playback finished.";
                            }
                            else
                            {
                                resultMessage =
                                    "Video playback error: " +
                                    videoPlayer_.getLastError();
                            }
                        }
                    }
                    catch (const std::exception &error)
                    {
                        resultMessage =
                            std::string("Video worker error: ") +
                            error.what();
                    }
                    catch (...)
                    {
                        resultMessage =
                            "Unknown video playback error.";
                    }

                    // SDL and FFmpeg resources are released
                    // in the same thread that initialized them.
                    videoPlayer_.shutdown();

                    {
                        std::lock_guard<std::mutex> lock(
                            videoMessageMutex_);

                        videoWorkerMessage_ =
                            std::move(resultMessage);
                    }

                    videoThreadRunning_ = false;
                });
        }
        catch (const std::exception &error)
        {
            videoThreadRunning_ = false;

            const std::string message =
                std::string("Could not start video thread: ") +
                error.what();

            updateStatus(message.c_str());
            return;
        }

        Fl::add_timeout(
            0.1,
            onVideoPlaybackPoll,
            this);

        updateStatus(
            "Video playback started. SDL window is opening.");
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Video playback error: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

void MainWindow::onVideoPause(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->videoThreadRunning_)
    {
        mainWindow->updateStatus(
            "No video is currently playing.");
        return;
    }

    mainWindow->videoPlayer_.pause();

    mainWindow->updateStatus(
        "Video playback paused.");
}

void MainWindow::onVideoResume(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->videoThreadRunning_)
    {
        mainWindow->updateStatus(
            "No video is currently playing.");
        return;
    }

    mainWindow->videoPlayer_.resume();

    mainWindow->updateStatus(
        "Video playback resumed.");
}

void MainWindow::onVideoStop(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->videoThreadRunning_)
    {
        mainWindow->updateStatus(
            "No video is currently playing.");
        return;
    }

    mainWindow->videoPlayer_.stop();

    mainWindow->updateStatus(
        "Stopping video playback...");
}

void MainWindow::stopVideoPlayback()
{
    if (videoThread_.joinable())
    {
        // Request stop from the worker.
        videoPlayer_.stop();

        // Wait until FFmpeg and SDL resources have
        // been released by the worker thread.
        videoThread_.join();
    }

    videoThreadRunning_ = false;
}

void MainWindow::onVideoPlaybackPoll(void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->pollVideoPlayback();
}

void MainWindow::pollVideoPlayback()
{
    if (videoThreadRunning_)
    {
        Fl::repeat_timeout(
            0.1,
            onVideoPlaybackPoll,
            this);

        return;
    }

    if (videoThread_.joinable())
        videoThread_.join();

    std::string message;

    {
        std::lock_guard<std::mutex> lock(
            videoMessageMutex_);

        message = videoWorkerMessage_;
        videoWorkerMessage_.clear();
    }

    if (!message.empty())
    {
        currentVideoLabel_->copy_label(
            "Video playback ended");

        currentVideoLabel_->redraw();

        updateStatus(message.c_str());
    }
}

// ==================================================
// Playlist playback
// ==================================================

void MainWindow::onPlayPlaylistTrack(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    int selected =
        mainWindow->playlistItemsBrowser_->value();

    if (selected <= 0)
        selected = 1;

    mainWindow->playPlaylistTrack(selected - 1);
}

void MainWindow::onPreviousPlaylistTrack(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (mainWindow->playlistItems_.empty())
    {
        mainWindow->updateStatus(
            "The playlist is empty.");
        return;
    }

    int index =
        mainWindow->currentPlaylistTrackIndex_;

    if (index <= 0)
        index = static_cast<int>(
                    mainWindow->playlistItems_.size()) -
                1;
    else
        --index;

    mainWindow->playPlaylistTrack(index);
}

void MainWindow::onNextPlaylistTrack(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (mainWindow->playlistItems_.empty())
    {
        mainWindow->updateStatus(
            "The playlist is empty.");
        return;
    }

    int index =
        mainWindow->currentPlaylistTrackIndex_ + 1;

    if (index >= static_cast<int>(
                     mainWindow->playlistItems_.size()))
    {
        index = 0;
    }

    mainWindow->playPlaylistTrack(index);
}

void MainWindow::playPlaylistTrack(int index)
{
    if (playlistItems_.empty())
    {
        updateStatus("The playlist is empty.");
        return;
    }

    if (index < 0 ||
        index >= static_cast<int>(playlistItems_.size()))
    {
        updateStatus("Invalid playlist track.");
        return;
    }

    const MediaRecord &record =
        playlistItems_[static_cast<std::size_t>(index)];

    if (!isAudioExtension(record.file.getExtension()))
    {
        updateStatus(
            "Selected playlist item is not an audio file.");
        return;
    }

    const std::string filePath =
        record.file.getPath();

    try
    {
        if (!std::filesystem::exists(filePath) ||
            !std::filesystem::is_regular_file(filePath))
        {
            updateStatus(
                "Audio file does not exist on disk.");
            return;
        }

        if (!audioPlayer_.isInitialized())
        {
            if (!audioPlayer_.initialize())
            {
                const std::string message =
                    "Audio initialization failed: " +
                    audioPlayer_.getLastError();

                updateStatus(message.c_str());
                return;
            }
        }

        if (!audioPlayer_.load(filePath))
        {
            const std::string message =
                "Failed to load playlist track: " +
                audioPlayer_.getLastError();

            updateStatus(message.c_str());
            return;
        }

        if (!audioPlayer_.play())
        {
            const std::string message =
                "Playback failed: " +
                audioPlayer_.getLastError();

            updateStatus(message.c_str());
            return;
        }

        currentPlaylistTrackIndex_ = index;

        playlistItemsBrowser_->value(index + 1);
        playlistItemsBrowser_->redraw();

        const std::string message =
            "Playing playlist track: " +
            record.file.getName();

        updateStatus(message.c_str());
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Playlist playback error: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

// ==================================================
// Add media to library
// ==================================================

void MainWindow::onAddMedia(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->mediaRepository_)
    {
        mainWindow->updateStatus(
            "Database is not connected.");
        return;
    }

    Fl_File_Chooser chooser(
        ".", "*",
        Fl_File_Chooser::SINGLE,
        "Select media file");

    chooser.show();

    while (chooser.shown())
        Fl::wait();

    const char *selectedPath = chooser.value();

    if (selectedPath == nullptr)
    {
        mainWindow->updateStatus(
            "Media selection cancelled.");
        return;
    }

    try
    {
        const std::filesystem::path path(selectedPath);

        if (!std::filesystem::exists(path) ||
            !std::filesystem::is_regular_file(path))
        {
            mainWindow->updateStatus(
                "Selected path is not a regular file.");
            return;
        }

        const std::uintmax_t fileSize =
            std::filesystem::file_size(path);

        MediaFile mediaFile(
            path.filename().string(),
            path.string(),
            fileSize);

        const std::int64_t id =
            mainWindow->mediaRepository_->add(mediaFile);

        mainWindow->refreshMediaList();

        const std::string message =
            "Media added successfully. ID: " +
            std::to_string(id);

        mainWindow->updateStatus(message.c_str());
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to add media: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Refresh media
// ==================================================

void MainWindow::onRefreshMedia(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->refreshMediaList();
}

// ==================================================
// Delete media record
// ==================================================

void MainWindow::onDeleteMedia(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->mediaRepository_)
    {
        mainWindow->updateStatus(
            "Database is not connected.");
        return;
    }

    const int selected =
        mainWindow->mediaBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mainWindow->mediaRecords_.size())
    {
        mainWindow->updateStatus(
            "Select a media file first.");
        return;
    }

    try
    {
        const MediaRecord &record =
            mainWindow->mediaRecords_.at(
                static_cast<std::size_t>(selected - 1));

        const bool removed =
            mainWindow->mediaRepository_->removeById(
                record.id);

        if (removed)
        {
            mainWindow->refreshMediaList();

            mainWindow->updateStatus(
                "Media removed from library. "
                "Original file remains on disk.");
        }
        else
        {
            mainWindow->updateStatus(
                "Media record was not found.");
        }
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to remove media: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Load, filter and sort media library
// ==================================================

void MainWindow::refreshMediaList()
{
    mediaBrowser_->clear();
    mediaRecords_.clear();

    if (!mediaRepository_)
    {
        updateStatus(
            "Media library unavailable: database is not connected.");
        return;
    }

    try
    {
        const std::vector<MediaRecord> allRecords =
            mediaRepository_->getAllRecords();

        for (const MediaRecord &record : allRecords)
        {
            if (!matchesCurrentFilter(record))
                continue;

            if (!matchesSearch(record))
                continue;

            mediaRecords_.push_back(record);
        }

        const int sortMode =
            sortChoice_ != nullptr
                ? sortChoice_->value()
                : 0;

        std::stable_sort(
            mediaRecords_.begin(),
            mediaRecords_.end(),
            [sortMode](const MediaRecord &a,
                       const MediaRecord &b)
            {
                const std::string nameA =
                    toLower(a.file.getName());

                const std::string nameB =
                    toLower(b.file.getName());

                switch (sortMode)
                {
                case 0:
                    return nameA < nameB;

                case 1:
                    return nameA > nameB;

                case 2:
                    return a.file.getSize() <
                           b.file.getSize();

                case 3:
                    return a.file.getSize() >
                           b.file.getSize();

                case 4:
                {
                    const std::string typeA =
                        getMediaType(a.file.getExtension());

                    const std::string typeB =
                        getMediaType(b.file.getExtension());

                    if (typeA != typeB)
                        return typeA < typeB;

                    const std::string extA =
                        toLower(a.file.getExtension());

                    const std::string extB =
                        toLower(b.file.getExtension());

                    if (extA != extB)
                        return extA < extB;

                    return nameA < nameB;
                }

                default:
                    return nameA < nameB;
                }
            });

        for (const MediaRecord &record : mediaRecords_)
        {
            std::ostringstream item;

            item << record.file.getName()
                 << "    |    "
                 << getMediaType(record.file.getExtension())
                 << "    |    "
                 << record.file.getExtension()
                 << "    |    "
                 << record.file.getSize()
                 << " bytes";

            mediaBrowser_->add(item.str().c_str());
        }

        const std::string message =
            activeSection_ + ": " +
            std::to_string(mediaRecords_.size()) +
            " file(s)";

        updateStatus(message.c_str());

        mediaBrowser_->redraw();
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to load media: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

// ==================================================
// Playlist list
// ==================================================

void MainWindow::refreshPlaylistList()
{
    playlistBrowser_->clear();
    playlistLibraryBrowser_->clear();
    playlistItemsBrowser_->clear();

    playlistRecords_.clear();
    playlistLibraryRecords_.clear();
    playlistItems_.clear();

    selectedPlaylistId_ = 0;
    currentPlaylistTrackIndex_ = -1;

    if (!playlistRepository_ || !mediaRepository_)
    {
        updateStatus("Database is not connected.");
        return;
    }

    try
    {
        playlistRecords_ =
            playlistRepository_->getAll();

        for (const PlaylistRecord &playlist : playlistRecords_)
        {
            std::ostringstream item;

            item << playlist.name
                 << " ("
                 << playlist.itemCount
                 << ")";

            playlistBrowser_->add(item.str().c_str());
        }

        playlistLibraryRecords_ =
            mediaRepository_->getAllRecords();

        for (const MediaRecord &record : playlistLibraryRecords_)
        {
            std::ostringstream item;

            item << record.file.getName()
                 << " | "
                 << getMediaType(record.file.getExtension());

            playlistLibraryBrowser_->add(item.str().c_str());
        }

        if (!playlistRecords_.empty())
        {
            playlistBrowser_->value(1);
            selectedPlaylistId_ =
                playlistRecords_[0].id;

            refreshPlaylistItems();
        }

        const std::string message =
            "Playlists: " +
            std::to_string(playlistRecords_.size()) +
            " | Library files: " +
            std::to_string(playlistLibraryRecords_.size());

        updateStatus(message.c_str());
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to load playlists: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

// ==================================================
// Playlist selection
// ==================================================

void MainWindow::onPlaylistSelected(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    const int selected =
        mainWindow->playlistBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mainWindow->playlistRecords_.size())
    {
        mainWindow->selectedPlaylistId_ = 0;
        mainWindow->playlistItems_.clear();
        mainWindow->playlistItemsBrowser_->clear();
        mainWindow->currentPlaylistTrackIndex_ = -1;
        return;
    }

    mainWindow->selectedPlaylistId_ =
        mainWindow->playlistRecords_[static_cast<std::size_t>(selected - 1)].id;

    mainWindow->currentPlaylistTrackIndex_ = -1;

    mainWindow->refreshPlaylistItems();
}

// ==================================================
// Playlist contents
// ==================================================

void MainWindow::refreshPlaylistItems()
{
    playlistItemsBrowser_->clear();
    playlistItems_.clear();
    currentPlaylistTrackIndex_ = -1;

    if (!playlistRepository_ ||
        selectedPlaylistId_ <= 0)
    {
        return;
    }

    try
    {
        playlistItems_ =
            playlistRepository_->getItems(
                selectedPlaylistId_);

        for (const MediaRecord &record : playlistItems_)
        {
            std::ostringstream item;

            item << record.file.getName()
                 << " | "
                 << getMediaType(record.file.getExtension());

            playlistItemsBrowser_->add(item.str().c_str());
        }

        playlistItemsBrowser_->redraw();
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to load playlist contents: ") +
            error.what();

        updateStatus(message.c_str());
    }
}

// ==================================================
// Create playlist
// ==================================================

void MainWindow::onCreatePlaylist(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->playlistRepository_)
    {
        mainWindow->updateStatus(
            "Database is not connected.");
        return;
    }

    const char *name =
        fl_input("Enter playlist name:");

    if (name == nullptr)
        return;

    if (std::string(name).empty())
    {
        mainWindow->updateStatus(
            "Playlist name cannot be empty.");
        return;
    }

    try
    {
        mainWindow->playlistRepository_->create(name);

        mainWindow->refreshPlaylistList();

        mainWindow->updateStatus(
            "Playlist created successfully.");
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to create playlist: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Delete playlist
// ==================================================

void MainWindow::onDeletePlaylist(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->playlistRepository_)
        return;

    if (mainWindow->selectedPlaylistId_ <= 0)
    {
        mainWindow->updateStatus(
            "Select a playlist first.");
        return;
    }

    const int answer =
        fl_choice(
            "Delete the selected playlist?",
            "Cancel",
            "Delete",
            nullptr);

    if (answer != 1)
        return;

    try
    {
        const bool removed =
            mainWindow->playlistRepository_->removePlaylist(
                mainWindow->selectedPlaylistId_);

        mainWindow->refreshPlaylistList();

        mainWindow->updateStatus(
            removed
                ? "Playlist deleted."
                : "Playlist was not found.");
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to delete playlist: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Add media to playlist
// ==================================================

void MainWindow::onAddToPlaylist(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->playlistRepository_)
        return;

    if (mainWindow->selectedPlaylistId_ <= 0)
    {
        mainWindow->updateStatus(
            "Select a playlist first.");
        return;
    }

    const int selected =
        mainWindow->playlistLibraryBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mainWindow->playlistLibraryRecords_.size())
    {
        mainWindow->updateStatus(
            "Select a media file from the library.");
        return;
    }

    try
    {
        const MediaRecord &record =
            mainWindow->playlistLibraryRecords_[static_cast<std::size_t>(selected - 1)];

        const bool added =
            mainWindow->playlistRepository_->addMedia(
                mainWindow->selectedPlaylistId_,
                record.id);

        mainWindow->refreshPlaylistList();

        mainWindow->updateStatus(
            added
                ? "Media added to playlist."
                : "This media is already in the playlist.");
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to add media to playlist: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Remove media from playlist
// ==================================================

void MainWindow::onRemoveFromPlaylist(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    if (!mainWindow->playlistRepository_)
        return;

    if (mainWindow->selectedPlaylistId_ <= 0)
    {
        mainWindow->updateStatus(
            "Select a playlist first.");
        return;
    }

    const int selected =
        mainWindow->playlistItemsBrowser_->value();

    if (selected <= 0 ||
        static_cast<std::size_t>(selected) >
            mainWindow->playlistItems_.size())
    {
        mainWindow->updateStatus(
            "Select a media file in the playlist.");
        return;
    }

    try
    {
        const MediaRecord &record =
            mainWindow->playlistItems_[static_cast<std::size_t>(selected - 1)];

        const bool removed =
            mainWindow->playlistRepository_->removeMedia(
                mainWindow->selectedPlaylistId_,
                record.id);

        mainWindow->refreshPlaylistList();

        mainWindow->updateStatus(
            removed
                ? "Media removed from playlist."
                : "Media was not found in playlist.");
    }
    catch (const std::exception &error)
    {
        const std::string message =
            std::string("Failed to remove media from playlist: ") +
            error.what();

        mainWindow->updateStatus(message.c_str());
    }
}

// ==================================================
// Refresh playlists
// ==================================================

void MainWindow::onRefreshPlaylists(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->refreshPlaylistList();
}

// ==================================================
// Status
// ==================================================

void MainWindow::updateStatus(const char *message)
{
    if (status_ == nullptr || message == nullptr)
        return;

    status_->copy_label(message);
    status_->redraw();
}

// ==================================================
// Run application
// ==================================================

int MainWindow::run()
{
    window_->show();
    return Fl::run();
}
