
#include <gtest/gtest.h>

#include "tasks/TaskManager.h"

TEST(TaskManagerTest, StartsEmpty)
{
    TaskManager manager;

    EXPECT_TRUE(manager.isEmpty());
    EXPECT_EQ(manager.getTotalCount(), 0);
}

TEST(TaskManagerTest, AddsTask)
{
    TaskManager manager;

    const int id = manager.addTask("Extract video frames");

    ASSERT_EQ(id, 1);
    EXPECT_EQ(manager.getTotalCount(), 1);
    EXPECT_EQ(manager.getPendingCount(), 1);
}

TEST(TaskManagerTest, GeneratesUniqueIds)
{
    TaskManager manager;

    const int first = manager.addTask("Task 1");
    const int second = manager.addTask("Task 2");

    EXPECT_NE(first, second);
    EXPECT_EQ(first, 1);
    EXPECT_EQ(second, 2);
}

TEST(TaskManagerTest, StartsNextTask)
{
    TaskManager manager;

    const int id = manager.addTask("Process image");

    EXPECT_TRUE(manager.startNextTask());

    const Task* task = manager.getTask(id);

    ASSERT_NE(task, nullptr);
    EXPECT_EQ(task->getStatus(), TaskStatus::Running);
}

TEST(TaskManagerTest, CompletesRunningTask)
{
    TaskManager manager;

    const int id = manager.addTask("Process video");

    manager.startNextTask();

    EXPECT_TRUE(manager.completeTask(id));

    EXPECT_EQ(
        manager.getTask(id)->getStatus(),
        TaskStatus::Completed
    );
}

TEST(TaskManagerTest, FailsRunningTask)
{
    TaskManager manager;

    const int id = manager.addTask("Process image");

    manager.startNextTask();

    EXPECT_TRUE(manager.failTask(id));

    EXPECT_EQ(
        manager.getTask(id)->getStatus(),
        TaskStatus::Failed
    );
}

TEST(TaskManagerTest, CannotCompletePendingTask)
{
    TaskManager manager;

    const int id = manager.addTask("Pending task");

    EXPECT_FALSE(manager.completeTask(id));
}

TEST(TaskManagerTest, CannotStartWhenQueueIsEmpty)
{
    TaskManager manager;

    EXPECT_FALSE(manager.startNextTask());
}

TEST(TaskManagerTest, CountsTaskStatuses)
{
    TaskManager manager;

    const int first = manager.addTask("Task 1");
    const int second = manager.addTask("Task 2");
    const int third = manager.addTask("Task 3");

    manager.startNextTask();
    manager.completeTask(first);

    manager.startNextTask();
    manager.failTask(second);

    EXPECT_EQ(manager.getCompletedCount(), 1);
    EXPECT_EQ(manager.getFailedCount(), 1);
    EXPECT_EQ(manager.getPendingCount(), 1);

    EXPECT_EQ(third, 3);
}

TEST(TaskManagerTest, ReturnsNullForUnknownId)
{
    TaskManager manager;

    EXPECT_EQ(manager.getTask(100), nullptr);
}

TEST(TaskManagerTest, RejectsEmptyDescription)
{
    TaskManager manager;

    EXPECT_THROW(
        manager.addTask(""),
        std::invalid_argument
    );
}

TEST(TaskManagerTest, ReturnsAllTasks)
{
    TaskManager manager;

    manager.addTask("Task 1");
    manager.addTask("Task 2");

    const auto tasks = manager.getAllTasks();

    ASSERT_EQ(tasks.size(), 2);
    EXPECT_EQ(tasks[0].getDescription(), "Task 1");
    EXPECT_EQ(tasks[1].getDescription(), "Task 2");
}

TEST(TaskManagerTest, CannotFailUnknownTask)
{
    TaskManager manager;

    EXPECT_FALSE(manager.failTask(100));
}

TEST(TaskManagerTest, CannotCompleteTaskTwice)
{
    TaskManager manager;

    const int id = manager.addTask("Task");

    manager.startNextTask();

    EXPECT_TRUE(manager.completeTask(id));
    EXPECT_FALSE(manager.completeTask(id));
}

TEST(TaskManagerTest, CannotFailCompletedTask)
{
    TaskManager manager;

    const int id = manager.addTask("Task");

    manager.startNextTask();
    manager.completeTask(id);

    EXPECT_FALSE(manager.failTask(id));
}
