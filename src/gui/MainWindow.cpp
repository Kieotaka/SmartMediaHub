
#include "gui/MainWindow.h"

#include <string>
#include <sstream>
#include <vector>

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Multiline_Output.H>
#include <FL/Fl_Window.H>

#include "core/AppInfo.h"
#include "tasks/Task.h"

namespace
{
    const char *getStatusName(TaskStatus status)
    {
        switch (status)
        {
        case TaskStatus::Pending:
            return "Pending";

        case TaskStatus::Running:
            return "Running";

        case TaskStatus::Completed:
            return "Completed";

        case TaskStatus::Failed:
            return "Failed";
        }

        return "Unknown";
    }
}

MainWindow::MainWindow()
    : window_(nullptr),
      content_(nullptr),
      status_(nullptr),
      taskPanel_(nullptr),
      taskInput_(nullptr),
      taskList_(nullptr)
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

    // Панель управления задачами.
    taskPanel_ = new Fl_Group(
        250, 100, 720, 470);

    taskPanel_->begin();

    Fl_Box *taskTitle = new Fl_Box(
        260, 105, 680, 40,
        "PROCESSING TASKS");

    taskTitle->labelsize(22);
    taskTitle->labelfont(FL_BOLD);
    taskTitle->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    Fl_Box *inputLabel = new Fl_Box(
        260, 155, 680, 25,
        "Enter task description:");

    inputLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    taskInput_ = new Fl_Input(
        260, 180, 480, 35);

    Fl_Button *addButton = new Fl_Button(
        755, 180, 150, 35,
        "Add task");

    addButton->callback(onAddTask, this);

    Fl_Box *listLabel = new Fl_Box(
        260, 230, 680, 25,
        "Task list:");

    listLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    taskList_ = new Fl_Multiline_Output(
        260, 255, 645, 190);

    taskList_->textfont(FL_COURIER);
    taskList_->textsize(14);

    Fl_Button *startButton = new Fl_Button(
        260, 465, 200, 40,
        "Start next task");

    Fl_Button *completeButton = new Fl_Button(
        475, 465, 200, 40,
        "Complete running");

    Fl_Button *failButton = new Fl_Button(
        690, 465, 215, 40,
        "Fail running");

    startButton->callback(onStartTask, this);
    completeButton->callback(onCompleteTask, this);
    failButton->callback(onFailTask, this);

    taskPanel_->end();

    taskPanel_->hide();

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

    refreshTaskList();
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

    const std::string name(section);

    if (name == "Processing tasks")
    {
        content_->hide();
        taskPanel_->show();

        refreshTaskList();
    }
    else
    {
        taskPanel_->hide();
        content_->show();

        if (name == "Medialibrary")
        {
            content_->copy_label(
                "Media library\n\n"
                "Your media files will appear here.");
        }
        else if (name == "Equipment")
        {
            content_->copy_label(
                "Studio equipment\n\n"
                "Equipment inventory will appear here.");
        }
    }

    updateStatus(section);

    window_->redraw();
}

void MainWindow::onAddTask(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow = static_cast<MainWindow *>(data);

    const char *description = mainWindow->taskInput_->value();

    if (description == nullptr ||
        std::string(description).empty())
    {
        mainWindow->updateStatus(
            "Enter a task description first.");

        return;
    }

    try
    {
        const int id = mainWindow->taskManager_.addTask(
            description);

        mainWindow->taskInput_->value("");

        mainWindow->refreshTaskList();

        const std::string message =
            "Task #" + std::to_string(id) + " added.";

        mainWindow->updateStatus(message.c_str());
    }
    catch (const std::exception &error)
    {
        mainWindow->updateStatus(error.what());
    }
}

void MainWindow::onStartTask(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow = static_cast<MainWindow *>(data);

    if (!mainWindow->taskManager_.startNextTask())
    {
        mainWindow->updateStatus(
            "No pending tasks in the queue.");

        return;
    }

    mainWindow->refreshTaskList();

    mainWindow->updateStatus(
        "Next task started.");
}

void MainWindow::onCompleteTask(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow = static_cast<MainWindow *>(data);

    const std::vector<Task> tasks =
        mainWindow->taskManager_.getAllTasks();

    for (const Task &task : tasks)
    {
        if (task.getStatus() == TaskStatus::Running)
        {
            mainWindow->taskManager_.completeTask(
                task.getId());

            mainWindow->refreshTaskList();

            mainWindow->updateStatus(
                "Task completed successfully.");

            return;
        }
    }

    mainWindow->updateStatus(
        "There are no running tasks.");
}

void MainWindow::onFailTask(
    Fl_Widget *,
    void *data)
{
    auto *mainWindow = static_cast<MainWindow *>(data);

    const std::vector<Task> tasks =
        mainWindow->taskManager_.getAllTasks();

    for (const Task &task : tasks)
    {
        if (task.getStatus() == TaskStatus::Running)
        {
            mainWindow->taskManager_.failTask(
                task.getId());

            mainWindow->refreshTaskList();

            mainWindow->updateStatus(
                "Task marked as failed.");

            return;
        }
    }

    mainWindow->updateStatus(
        "There are no running tasks.");
}

void MainWindow::refreshTaskList()
{
    std::ostringstream output;

    output << "ID    DESCRIPTION"
           << "                         STATUS\n";

    output << "------------------------------------------------"
           << "----------------\n";

    const std::vector<Task> tasks =
        taskManager_.getAllTasks();

    if (tasks.empty())
    {
        output << "No tasks yet. Add your first task above.\n";
    }

    for (const Task &task : tasks)
    {
        output << "#"
               << task.getId()
               << "    "
               << task.getDescription()
               << "    ["
               << getStatusName(task.getStatus())
               << "]\n";
    }

    output << "\nTotal tasks: "
           << taskManager_.getTotalCount()
           << " | Pending: "
           << taskManager_.getPendingCount()
           << " | Running: "
           << taskManager_.getRunningCount()
           << " | Completed: "
           << taskManager_.getCompletedCount()
           << " | Failed: "
           << taskManager_.getFailedCount();

    taskList_->value(output.str().c_str());

    taskList_->redraw();
}

void MainWindow::updateStatus(const char *message)
{
    status_->copy_label(message);
    status_->redraw();
}

int MainWindow::run()
{
    window_->show();

    return Fl::run();
}
