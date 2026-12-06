
#pragma once

#include <string>

enum class TaskStatus
{
    Pending,
    Running,
    Completed,
    Failed
};

class Task
{
public:
    Task(int id, const std::string& description);

    int getId() const;
    const std::string& getDescription() const;
    TaskStatus getStatus() const;

    void setStatus(TaskStatus status);

private:
    int id_;
    std::string description_;
    TaskStatus status_;
};
