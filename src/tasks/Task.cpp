
#include "tasks/Task.h"

#include <stdexcept>
#include <utility>

Task::Task(int id, const std::string& description)
    : id_(id),
      description_(description),
      status_(TaskStatus::Pending)
{
    if (id <= 0)
    {
        throw std::invalid_argument("Task ID must be positive");
    }

    if (description.empty())
    {
        throw std::invalid_argument("Task description cannot be empty");
    }
}

int Task::getId() const
{
    return id_;
}

const std::string& Task::getDescription() const
{
    return description_;
}

TaskStatus Task::getStatus() const
{
    return status_;
}

void Task::setStatus(TaskStatus status)
{
    status_ = status;
}
