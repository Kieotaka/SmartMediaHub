
#pragma once

#include "database/Database.h"
#include "database/MediaRepository.h"
#include "database/MediaRecord.h"

#include <memory>
#include <string>
#include <vector>

class Fl_Window;
class Fl_Box;
class Fl_Widget;
class Fl_Group;
class Fl_Browser;

class MainWindow
{
public:
    MainWindow();
    ~MainWindow();

    MainWindow(const MainWindow &) = delete;
    MainWindow &operator=(const MainWindow &) = delete;

    int run();

private:
    // Main window
    Fl_Window *window_;
    Fl_Box *content_;
    Fl_Box *status_;

    // Media library
    Fl_Group *mediaPanel_;
    Fl_Browser *mediaBrowser_;

    // Database
    std::unique_ptr<Database> database_;
    std::unique_ptr<MediaRepository> mediaRepository_;

    // Records currently displayed in the browser
    std::vector<MediaRecord> mediaRecords_;

    // Current section: All Media, Photos, Music, Videos, Playlists
    std::string activeSection_;

    // Navigation
    static void onNavigation(Fl_Widget *widget, void *data);
    void showSection(const char *section);

    // Media actions
    static void onAddMedia(Fl_Widget *widget, void *data);
    static void onRefreshMedia(Fl_Widget *widget, void *data);
    static void onDeleteMedia(Fl_Widget *widget, void *data);

    void refreshMediaList();

    // Helpers
    void updateStatus(const char *message);
    bool matchesCurrentFilter(const MediaRecord &record) const;
};
