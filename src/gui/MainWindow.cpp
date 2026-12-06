#include "gui/MainWindow.h"
#include <string>
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Window.H>

#include "core/AppInfo.h"

MainWindow::MainWindow()
    : window_(nullptr),
      content_(nullptr),
      status_(nullptr)
{
    window_ = new Fl_Window(
        1000,
        650,
        "Smart Media Hub");

    window_->begin();

    // Заголовок приложения.
    Fl_Box *header = new Fl_Box(
        0, 0, 1000, 70,
        "SMART MEDIA HUB");

    header->box(FL_FLAT_BOX);
    header->color(0x26354B00);
    header->labelcolor(FL_WHITE);
    header->labelfont(FL_BOLD);
    header->labelsize(24);

    // Боковая панель.
    Fl_Group *sidebar = new Fl_Group(
        0, 70, 220, 520);

    sidebar->box(FL_FLAT_BOX);
    sidebar->color(0xE8EDF300);

    const int buttonX = 15;
    const int buttonWidth = 190;
    const int buttonHeight = 45;

    Fl_Button *mediaButton = new Fl_Button(
        buttonX, 100,
        buttonWidth, buttonHeight,
        "Medialibrary");

    Fl_Button *tasksButton = new Fl_Button(
        buttonX, 160,
        buttonWidth, buttonHeight,
        "Processing tasks");

    Fl_Button *equipmentButton = new Fl_Button(
        buttonX, 220,
        buttonWidth, buttonHeight,
        "Equipment");

    mediaButton->callback(onNavigation, this);
    tasksButton->callback(onNavigation, this);
    equipmentButton->callback(onNavigation, this);

    sidebar->end();

    // Основная область.
    content_ = new Fl_Box(
        250, 110, 700, 400,
        "Welcome to Smart Media Hub!");

    content_->box(FL_FLAT_BOX);
    content_->color(FL_WHITE);
    content_->labelsize(22);
    content_->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);

    // Строка состояния.
    status_ = new Fl_Box(
        0, 590, 1000, 60,
        "Application is ready");

    status_->box(FL_FLAT_BOX);
    status_->color(0xDCE3EC00);
    status_->labelsize(14);
    status_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    window_->end();

    window_->resizable(window_);
}

MainWindow::~MainWindow()
{
    delete window_;
}

void MainWindow::onNavigation(
    Fl_Widget *widget,
    void *data)
{
    auto *mainWindow = static_cast<MainWindow *>(data);

    mainWindow->showSection(widget->label());
}

void MainWindow::showSection(const char *section)
{
    if (section == nullptr)
    {
        return;
    }

    if (std::string(section) == "Medialibrary")
    {
        content_->copy_label(
            "Media library\n\n"
            "Your media files will appear here.");
    }
    else if (std::string(section) == "Processing tasks")
    {
        content_->copy_label(
            "Processing tasks\n\n"
            "Task queue will appear here.");
    }
    else if (std::string(section) == "Equipment")
    {
        content_->copy_label(
            "Studio equipment\n\n"
            "Equipment inventory will appear here.");
    }

    status_->copy_label(section);

    content_->redraw();
    status_->redraw();
}

int MainWindow::run()
{
    window_->show();

    return Fl::run();
}
