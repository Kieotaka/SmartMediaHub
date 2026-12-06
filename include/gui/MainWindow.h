
#pragma once

#include "tasks/TaskManager.h"

class Fl_Window;
class Fl_Box;
class Fl_Widget;
class Fl_Group;
class Fl_Input;
class Fl_Multiline_Output;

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

    Fl_Group *taskPanel_;
    Fl_Input *taskInput_;
    Fl_Multiline_Output *taskList_;

    TaskManager taskManager_;

    static void onNavigation(Fl_Widget *widget, void *data);
    static void onAddTask(Fl_Widget *widget, void *data);
    static void onStartTask(Fl_Widget *widget, void *data);
    static void onCompleteTask(Fl_Widget *widget, void *data);
    static void onFailTask(Fl_Widget *widget, void *data);

    void showSection(const char *section);
    void refreshTaskList();
    void updateStatus(const char *message);
};
