//
// Created by nikita on 2/21/19.
//

#include <catch2/catch.hpp>
#include <random>
#include "../TaskManager/TasksManager.h"

unsigned pow(unsigned x, unsigned n) {
  unsigned res = 1;
  for (unsigned i = 0; i < n; i++) {
    res *= x;
  }
  return res;
}

string getStr(unsigned a, unsigned n) {
  string ans;
  ans.resize(n);
  for (unsigned i = 0; i < n; i++) {
    ans[i] = (a % 3 == 0) ? ' ' : (a % 3 == 1) ? 'a' : ';';
    a /= 3;
  }
  return ans;
}

TEST_CASE("test all strings", "[.task][long]") {
  for (unsigned i = 0; i < 7; i++) {
    for (unsigned i2 = 0; i2 < ::pow(3, i); i2++) {
      for (unsigned i1 = 0; i1 < 7; i1++) {
        for (unsigned i3 = 0; i3 < ::pow(3, i1); i3++) {
          string resString, name = getStr(i2, i), comment = getStr(i3, i1);
          {
            Task t(name, comment);
            resString = t.toString();
          }
          {
            auto t = Task(resString);
            REQUIRE(t.getName() == name);
            REQUIRE(t.getComment() == comment);
          }
        }
      }
    }
  }
}

TEST_CASE("empty task", "[task]") {
  string resString;
  {
    Task t;
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName().empty());
    REQUIRE(t.getComment().empty());
  }
}

TEST_CASE("common task", "[task]") {
  string resString;
  {
    Task t("name", "comment");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name");
    REQUIRE(t.getComment() == "comment");
  }
}

TEST_CASE("empty comment", "[task]") {
  string resString;
  {
    Task t("name", "");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name");
    REQUIRE(t.getComment().empty());
  }
}

TEST_CASE("empty name", "[task]") {
  string resString;
  {
    Task t("", "comment");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName().empty());
    REQUIRE(t.getComment() == "comment");
  }
}

TEST_CASE("name with spaces", "[task]") {
  string resString;
  auto timePoint = chrono::system_clock::now();
  {
    Task t(timePoint, "name with spaces", "comment");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name with spaces");
    REQUIRE(t.getComment() == "comment");
    REQUIRE(chrono::duration_cast<chrono::seconds>(
        t.getCreationTime().time_since_epoch() - timePoint.time_since_epoch()).count() == 0);
  }
}

TEST_CASE("comment with spaces", "[task]") {
  string resString;

  {
    Task t("name", "comment with spaces");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name");
    REQUIRE(t.getComment() == "comment with spaces");
  }
}

TEST_CASE("name and comment with spaces", "[task]") {
  string resString;

  {
    Task t("name with spaces", "comment with spaces");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name with spaces");
    REQUIRE(t.getComment() == "comment with spaces");
  }
}

TEST_CASE("name with spaces and empty comment", "[task]") {
  string resString;

  {
    Task t("name with spaces", "");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name with spaces");
    REQUIRE(t.getComment().empty());
  }
}

TEST_CASE("empty name and comment with spaces", "[task]") {
  string resString;
  {
    Task t("", "comment with spaces");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName().empty());
    REQUIRE(t.getComment() == "comment with spaces");
  }

}

TEST_CASE("name and comment starts with spaces", "[task]") {
  string resString;
  {
    Task t("name", " comment with spaces");
    resString = t.toString();
  }
  {
    auto t = Task(resString);
    REQUIRE(t.getName() == "name");
    REQUIRE(t.getComment() == " comment with spaces");
  }

}

TEST_CASE("operation at task", "[tasksManager]") {
  Task task("task", "some task for test");
  {
    ListsManager manager;
    TasksManager t(manager);
    REQUIRE(t.getBunch().empty());
    auto newTask = new Task(task);
    t.addTask(newTask);

    auto comp = t.getCompleted();
    auto tasks = t.getBunch();
    auto removed = t.getRemoved();
    REQUIRE(comp.empty());
    REQUIRE(removed.empty());
    REQUIRE(tasks.size() == 1);
    REQUIRE(tasks[0]->operator==(task));

    t.completeTask(newTask);

    tasks = t.getBunch();
    comp = t.getCompleted();
    removed = t.getRemoved();
    REQUIRE(tasks.empty());
    REQUIRE(removed.empty());
    REQUIRE(comp.size() == 1);
    REQUIRE(comp[0]->operator==(task));

    t.removeTask(newTask);

    tasks = t.getBunch();
    comp = t.getCompleted();
    removed = t.getRemoved();
    REQUIRE(tasks.empty());
    REQUIRE(comp.empty());
    REQUIRE(removed.size() == 1);
    REQUIRE(removed[0]->operator==(task));
  }
}

TEST_CASE("operation at two tasks", "[tasksManager]") {
  Task task("task", "some task for test"), task1("another task", "new task");
  {
    ListsManager manager;
    TasksManager t(manager);
    REQUIRE(t.getBunch().empty());
    auto newTask = new Task(task), newTask1 = new Task(task1);
    t.addTask(newTask);

    auto comp = t.getCompleted();
    auto tasks = t.getBunch();
    auto removed = t.getRemoved();
    REQUIRE(comp.empty());
    REQUIRE(removed.empty());
    REQUIRE(tasks.size() == 1);
    REQUIRE(tasks[0]->operator==(task));

    REQUIRE_THROWS_WITH(t.addTask(newTask), Catch::Contains("already"));
    t.addTask(newTask1);

    tasks = t.getBunch();
    comp = t.getCompleted();
    removed = t.getRemoved();
    REQUIRE(comp.empty());
    REQUIRE(removed.empty());
    REQUIRE(tasks.size() == 2);
    REQUIRE(find_if(tasks.begin(), tasks.end(), [task](Task *elem) { return elem->operator==(task); }) != tasks.end());
    REQUIRE(find_if(tasks.begin(), tasks.end(), [task1](Task *elem) { return elem->operator==(task1); }) != tasks.end());

    t.completeTask(newTask);

    tasks = t.getBunch();
    comp = t.getCompleted();
    removed = t.getRemoved();
    REQUIRE(removed.empty());
    REQUIRE(tasks.size() == 1);
    REQUIRE(tasks[0]->operator==(task1));
    REQUIRE(comp.size() == 1);
    REQUIRE(comp[0]->operator==(task));

    t.removeTask(newTask1);

    tasks = t.getBunch();
    comp = t.getCompleted();
    removed = t.getRemoved();
    REQUIRE(tasks.empty());
    REQUIRE(comp.size() == 1);
    REQUIRE(comp[0]->operator==(task));
    REQUIRE(removed.size() == 1);
    REQUIRE(removed[0]->operator==(task1));
  }
}

TEST_CASE("auto saving task", "[tasksManager]") {
  Task task("task", "some task for test");
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    REQUIRE(t.getRemoved().empty());
    REQUIRE(t.getBunch().empty());
    t.addTask(new Task(task));
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    REQUIRE(t.getRemoved().empty());
    auto tasks = t.getBunch();
    REQUIRE_FALSE(tasks.empty());
    REQUIRE(tasks[0]->operator==(task));
  }
}

TEST_CASE("auto saving two tasks", "[tasksManager]") {
  Task task("task", "some task for test"), task1("some another task", " just for test ");
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    REQUIRE(t.getRemoved().empty());
    REQUIRE(t.getBunch().empty());
    t.addTask(new Task(task));
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    REQUIRE(t.getRemoved().empty());
    auto tasks = t.getBunch();
    REQUIRE(tasks.size() == 1);
    REQUIRE(tasks[0]->operator==(task));
    t.addTask(new Task(task1));
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    REQUIRE(t.getRemoved().empty());
    auto tasks = t.getBunch();
    REQUIRE(tasks.size() == 2);
    REQUIRE(find_if(tasks.begin(), tasks.end(), [task](Task *elem) { return elem->operator==(task); }) != tasks.end());
    auto taskPos1 = find_if(tasks.begin(), tasks.end(), [task1](Task *elem) { return elem->operator==(task1); });
    REQUIRE(taskPos1 != tasks.end());
    t.removeTask(*taskPos1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    manager.forceOpenLists();
    TasksManager t(manager);
    REQUIRE(t.getCompleted().empty());
    auto removed = t.getRemoved();
    REQUIRE(removed.size() == 1);
    REQUIRE(removed[0]->operator==(task1));
    REQUIRE(t.getCompleted().empty());
    auto tasks = t.getBunch();
    REQUIRE(tasks.size() == 1);
    REQUIRE(tasks[0]->operator==(task));
  }
}