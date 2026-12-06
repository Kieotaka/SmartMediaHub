
#include "tasks/TaskManager.h"

#include <algorithm>
#include <stdexcept>

TaskManager::TaskManager()
    : nextId_(1)
{
}

int TaskManager::addTask(const std::string& description)
{
    if (description.empty())
    {
        throw std::invalid_argument("Task description cannot be empty");
    }

    const int id = nextId_++;

    tasks_.emplace_back(id, description);
    pendingQueue_.push(id);

    return id;
}

bool TaskManager::startNextTask()
{
    while (!pendingQueue_.empty())
    {
        const int id = pendingQueue_.front();
        pendingQueue_.pop();

        Task* task = findTask(id);

        if (task != nullptr &&
            task->getStatus() == TaskStatus::Pending)
        {
            task->setStatus(TaskStatus::Running);
            return true;
        }
    }

    return false;
}

bool TaskManager::completeTask(int id)
{
    Task* task = findTask(id);

    if (task == nullptr ||
        task->getStatus() != TaskStatus::Running)
    {
        return false;
    }

    task->setStatus(TaskStatus::Completed);
    return true;
}

bool TaskManager::failTask(int id)
{
    Task* task = findTask(id);

    if (task == nullptr ||
        task->getStatus() != TaskStatus::Running)
    {
        return false;
    }

    task->setStatus(TaskStatus::Failed);
    return true;
}

const Task* TaskManager::getTask(int id) const
{
    return findTask(id);
}

std::vector<Task> TaskManager::getAllTasks() const
{
    return tasks_;
}

std::size_t TaskManager::getPendingCount() const
{
    return static_cast<std::size_t>(
        std::count_if(
            tasks_.begin(),
            tasks_.end(),
            [](const Task& task)
            {
                return task.getStatus() == TaskStatus::Pending;
            }
        )
    );
}

std::size_t TaskManager::getRunningCount() const
{
    return static_cast<std::size_t>(
        std::count_if(
            tasks_.begin(),
            tasks_.end(),
            [](const Task& task)
            {
                return task.getStatus() == TaskStatus::Running;
            }
        )
    );
}

std::size_t TaskManager::getCompletedCount() const
{
    return static_cast<std::size_t>(
        std::count_if(
            tasks_.begin(),
            tasks_.end(),
            [](const Task& task)
            {
                return task.getStatus() == TaskStatus::Completed;
            }
        )
    );
}

std::size_t TaskManager::getFailedCount() const
{
    return static_cast<std::size_t>(
        std::count_if(
            tasks_.begin(),
            tasks_.end(),
            [](const Task& task)
            {
                return task.getStatus() == TaskStatus::Failed;
            }
        )
    );
}

std::size_t TaskManager::getTotalCount() const
{
    return tasks_.size();
}

bool TaskManager::isEmpty() const
{
    return tasks_.empty();
}

Task* TaskManager::findTask(int id)
{
    for (Task& task : tasks_)
    {
        if (task.getId() == id)
        {
            return &task;
        }
    }

    return nullptr;
}

const Task* TaskManager::findTask(int id) const
{
    for (const Task& task : tasks_)
    {
        if (task.getId() == id)
        {
            return &task;
        }
    }

    return nullptr;
}
