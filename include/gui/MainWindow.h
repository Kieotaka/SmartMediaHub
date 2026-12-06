
#pragma once

#include "audio/AudioPlayer.h"
#include "video/VideoPlayer.h"

#include "database/Database.h"
#include "database/MediaRepository.h"
#include "database/MediaRecord.h"
#include "database/PlaylistRepository.h"
#include "database/PlaylistRecord.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class Fl_Window;
class Fl_Box;
class Fl_Widget;
class Fl_Group;
class Fl_Browser;
class Fl_Input;
class Fl_Choice;
class Fl_Button;

class MainWindow
{
public:
    MainWindow();
    ~MainWindow();

    MainWindow(const MainWindow &) = delete;
    MainWindow &operator=(const MainWindow &) = delete;

    int run();

private:
    Fl_Window *window_;
    Fl_Box *content_;
    Fl_Box *status_;

    // Media library
    Fl_Group *mediaPanel_;
    Fl_Browser *mediaBrowser_;
    Fl_Input *searchInput_;
    Fl_Choice *sortChoice_;

    // Audio player
    Fl_Group *audioControlsPanel_;
    Fl_Box *currentTrackLabel_;
    Fl_Button *playButton_;
    Fl_Button *pauseButton_;
    Fl_Button *resumeButton_;
    Fl_Button *stopButton_;

    smh::AudioPlayer audioPlayer_;

    // Video player
    Fl_Group *videoControlsPanel_;
    Fl_Box *currentVideoLabel_;
    Fl_Button *videoPlayButton_;
    Fl_Button *videoPauseButton_;
    Fl_Button *videoResumeButton_;
    Fl_Button *videoStopButton_;

    smh::VideoPlayer videoPlayer_;
    std::thread videoThread_;

    std::atomic<bool> videoThreadRunning_{false};

    std::mutex videoMessageMutex_;
    std::string videoWorkerMessage_;

    // Playlist interface
    Fl_Group *playlistPanel_;
    Fl_Browser *playlistBrowser_;
    Fl_Browser *playlistLibraryBrowser_;
    Fl_Browser *playlistItemsBrowser_;

    // Playlist playback controls
    Fl_Button *playlistPlayButton_;
    Fl_Button *playlistPreviousButton_;
    Fl_Button *playlistNextButton_;

    int currentPlaylistTrackIndex_ = -1;

    // Database
    std::unique_ptr<Database> database_;
    std::unique_ptr<MediaRepository> mediaRepository_;
    std::unique_ptr<PlaylistRepository> playlistRepository_;

    // Currently displayed records
    std::vector<MediaRecord> mediaRecords_;
    std::vector<MediaRecord> playlistLibraryRecords_;
    std::vector<MediaRecord> playlistItems_;
    std::vector<PlaylistRecord> playlistRecords_;

    std::string activeSection_;
    std::int64_t selectedPlaylistId_ = 0;

    // Navigation
    static void onNavigation(Fl_Widget *widget, void *data);
    void showSection(const char *section);

    // Media actions
    static void onAddMedia(Fl_Widget *widget, void *data);
    static void onRefreshMedia(Fl_Widget *widget, void *data);
    static void onDeleteMedia(Fl_Widget *widget, void *data);

    // Search and sorting
    static void onSearchChanged(Fl_Widget *widget, void *data);
    static void onSortChanged(Fl_Widget *widget, void *data);

    // Audio player actions
    static void onPlay(Fl_Widget *widget, void *data);
    static void onPause(Fl_Widget *widget, void *data);
    static void onResume(Fl_Widget *widget, void *data);
    static void onStop(Fl_Widget *widget, void *data);

    void playSelectedTrack();

    // Video player actions
    static void onVideoPlay(Fl_Widget *widget, void *data);
    static void onVideoPause(Fl_Widget *widget, void *data);
    static void onVideoResume(Fl_Widget *widget, void *data);
    static void onVideoStop(Fl_Widget *widget, void *data);

    void playSelectedVideo();
    void stopVideoPlayback();

    static void onVideoPlaybackPoll(void *data);
    void pollVideoPlayback();

    // Playlist playback actions
    static void onPlayPlaylistTrack(Fl_Widget *widget, void *data);
    static void onPreviousPlaylistTrack(Fl_Widget *widget, void *data);
    static void onNextPlaylistTrack(Fl_Widget *widget, void *data);

    void playPlaylistTrack(int index);

    // Playlist actions
    static void onPlaylistSelected(Fl_Widget *widget, void *data);
    static void onCreatePlaylist(Fl_Widget *widget, void *data);
    static void onDeletePlaylist(Fl_Widget *widget, void *data);
    static void onAddToPlaylist(Fl_Widget *widget, void *data);
    static void onRemoveFromPlaylist(Fl_Widget *widget, void *data);
    static void onRefreshPlaylists(Fl_Widget *widget, void *data);

    // Data refresh
    void refreshMediaList();
    void refreshPlaylistList();
    void refreshPlaylistItems();

    // Helpers
    void updateStatus(const char *message);
    bool matchesCurrentFilter(const MediaRecord &record) const;
    bool matchesSearch(const MediaRecord &record) const;
};
