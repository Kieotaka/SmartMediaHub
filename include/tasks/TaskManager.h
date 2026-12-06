
#pragma once

#include <queue>
#include <vector>
#include <cstddef>

#include "tasks/Task.h"

class TaskManager
{
public:
    TaskManager();

    int addTask(const std::string& description);

    bool startNextTask();
    bool completeTask(int id);
    bool failTask(int id);

    const Task* getTask(int id) const;
    std::vector<Task> getAllTasks() const;

    std::size_t getPendingCount() const;
    std::size_t getRunningCount() const;
    std::size_t getCompletedCount() const;
    std::size_t getFailedCount() const;
    std::size_t getTotalCount() const;

    bool isEmpty() const;

private:
    std::vector<Task> tasks_;
    std::queue<int> pendingQueue_;
    int nextId_;

    Task* findTask(int id);
    const Task* findTask(int id) const;
};
