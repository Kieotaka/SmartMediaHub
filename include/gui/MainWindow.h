#pragma once

class Fl_Window;
class Fl_Box;
class Fl_Widget;

class MainWindow
{
public:
    MainWindow();
    ~MainWindow();

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;

    int run();

private:
    Fl_Window* window_;
    Fl_Box* content_;
    Fl_Box* status_;

    static void onNavigation(Fl_Widget* widget, void* data);

    void showSection(const char* section);
};
