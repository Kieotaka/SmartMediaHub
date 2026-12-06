
#include "gui/MainWindow.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_File_Chooser.H>

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>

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

        return ext == ".jpg" ||
               ext == ".jpeg" ||
               ext == ".png" ||
               ext == ".bmp" ||
               ext == ".gif" ||
               ext == ".webp" ||
               ext == ".tif" ||
               ext == ".tiff";
    }

    bool isAudioExtension(const std::string &extension)
    {
        const std::string ext = toLower(extension);

        return ext == ".mp3" ||
               ext == ".wav" ||
               ext == ".flac" ||
               ext == ".ogg" ||
               ext == ".aac" ||
               ext == ".m4a" ||
               ext == ".wma";
    }

    bool isVideoExtension(const std::string &extension)
    {
        const std::string ext = toLower(extension);

        return ext == ".mp4" ||
               ext == ".avi" ||
               ext == ".mkv" ||
               ext == ".mov" ||
               ext == ".wmv" ||
               ext == ".webm" ||
               ext == ".mpeg" ||
               ext == ".mpg";
    }

    const char *getMediaType(const std::string &extension)
    {
        if (isPhotoExtension(extension))
        {
            return "Photo";
        }

        if (isAudioExtension(extension))
        {
            return "Audio";
        }

        if (isVideoExtension(extension))
        {
            return "Video";
        }

        return "Other";
    }
}

MainWindow::MainWindow()
    : window_(nullptr),
      content_(nullptr),
      status_(nullptr),
      mediaPanel_(nullptr),
      mediaBrowser_(nullptr),
      activeSection_("All Media")
{
    window_ = new Fl_Window(
        1100,
        700,
        "Smart Media Hub");

    window_->begin();

    // --------------------------------------------------
    // Header
    // --------------------------------------------------

    Fl_Box *header = new Fl_Box(
        0, 0, 1100, 75,
        "SMART MEDIA HUB");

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

    const int buttonX = 15;
    const int buttonWidth = 190;
    const int buttonHeight = 45;
    const int buttonGap = 12;

    const char *sections[] =
        {
            "All Media",
            "Photos",
            "Music",
            "Videos",
            "Playlists"};

    for (int i = 0; i < 5; ++i)
    {
        Fl_Button *button = new Fl_Button(
            buttonX,
            105 + i * (buttonHeight + buttonGap),
            buttonWidth,
            buttonHeight,
            sections[i]);

        button->callback(onNavigation, this);
    }

    sidebar->end();

    // --------------------------------------------------
    // Default content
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

    // --------------------------------------------------
    // Media library panel
    // --------------------------------------------------

    mediaPanel_ = new Fl_Group(
        245, 95, 835, 525);

    mediaPanel_->begin();

    Fl_Box *mediaTitle = new Fl_Box(
        260, 100, 800, 45,
        "ALL MEDIA");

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

    mediaBrowser_ = new Fl_Browser(
        260, 185, 800, 340);

    mediaBrowser_->type(FL_HOLD_BROWSER);
    mediaBrowser_->textsize(14);

    Fl_Button *addMediaButton = new Fl_Button(
        260, 550, 240, 45,
        "Add media");

    Fl_Button *refreshMediaButton = new Fl_Button(
        520, 550, 240, 45,
        "Refresh library");

    Fl_Button *deleteMediaButton = new Fl_Button(
        780, 550, 280, 45,
        "Remove from library");

    addMediaButton->callback(onAddMedia, this);
    refreshMediaButton->callback(onRefreshMedia, this);
    deleteMediaButton->callback(onDeleteMedia, this);

    mediaPanel_->end();
    mediaPanel_->hide();

    // --------------------------------------------------
    // Status bar
    // --------------------------------------------------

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

    // --------------------------------------------------
    // Database connection
    // --------------------------------------------------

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

            updateStatus(
                "Connected to PostgreSQL database.");

            showSection("All Media");
        }
        catch (const std::exception &error)
        {
            mediaRepository_.reset();
            database_.reset();

            const std::string message =
                std::string("Database connection failed: ") +
                error.what();

            updateStatus(message.c_str());
        }
    }
}

MainWindow::~MainWindow()
{
    delete window_;
}

// --------------------------------------------------
// Navigation
// --------------------------------------------------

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
    {
        return;
    }

    activeSection_ = section;

    content_->hide();
    mediaPanel_->hide();

    if (activeSection_ == "Playlists")
    {
        content_->copy_label(
            "PLAYLISTS\n\n"
            "Create and manage your music and video playlists.\n\n"
            "Playlist management will be added in the next stage.");

        content_->show();

        updateStatus("Playlist section");
    }
    else
    {
        mediaPanel_->show();

        refreshMediaList();

        updateStatus(activeSection_.c_str());
    }

    window_->redraw();
}

// --------------------------------------------------
// Media filtering
// --------------------------------------------------

bool MainWindow::matchesCurrentFilter(
    const MediaRecord &record) const
{
    const std::string extension =
        record.file.getExtension();

    if (activeSection_ == "All Media")
    {
        return true;
    }

    if (activeSection_ == "Photos")
    {
        return isPhotoExtension(extension);
    }

    if (activeSection_ == "Music")
    {
        return isAudioExtension(extension);
    }

    if (activeSection_ == "Videos")
    {
        return isVideoExtension(extension);
    }

    return false;
}

// --------------------------------------------------
// Add media
// --------------------------------------------------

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
        ".",
        "*",
        Fl_File_Chooser::SINGLE,
        "Select media file");

    chooser.show();

    while (chooser.shown())
    {
        Fl::wait();
    }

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

// --------------------------------------------------
// Refresh media
// --------------------------------------------------

void MainWindow::onRefreshMedia(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow =
        static_cast<MainWindow *>(data);

    mainWindow->refreshMediaList();
}

// --------------------------------------------------
// Delete media record
// --------------------------------------------------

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

// --------------------------------------------------
// Load media library
// --------------------------------------------------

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
            {
                continue;
            }

            mediaRecords_.push_back(record);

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

        if (mediaRecords_.empty())
        {
            const std::string message =
                "No files in section: " + activeSection_;

            updateStatus(message.c_str());
        }
        else
        {
            const std::string message =
                activeSection_ + ": " +
                std::to_string(mediaRecords_.size()) +
                " file(s)";

            updateStatus(message.c_str());
        }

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

// --------------------------------------------------
// Status
// --------------------------------------------------

void MainWindow::updateStatus(const char *message)
{
    status_->copy_label(message);
    status_->redraw();
}

// --------------------------------------------------
// Run application
// --------------------------------------------------

int MainWindow::run()
{
    window_->show();

    return Fl::run();
}
