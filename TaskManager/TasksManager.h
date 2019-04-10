//
// Created by nikita on 2/15/19.
//

#ifndef LISTTEST_TASKSMANAGER_H
#define LISTTEST_TASKSMANAGER_H

#include "Task.h"
#include "../List/ListsManager.h"

using namespace std;

class TasksManager {
  enum ListType : unsigned {
    Removed = 0, Completed, Bunch, DateSpecified, Circled, TimeSpecified
  };
  array<List *, 6> lists;
  set<pair<Task *, ListType>, function<bool(pair<Task *, ListType>, pair<Task *, ListType>)>> tasks;
  vector<Task *> typedTasks[6];

  void addTaskToList(Task *task, ListType type);

  void removeTaskFromList(Task *task);

public:
  explicit TasksManager(ListsManager &manager);

  ~TasksManager();

  vector<Task *> getCompleted();

  vector<Task *> getRemoved();

  vector<Task *> getBunch();

  /*vector<ContinuousTask *> getDateSpecified();

  vector<CircledTask *> getCircled();

  vector<TimeTask *> getTimeSpecified();*/

  void addTask(Task *newTask);

  void completeTask(Task *task);

  void removeTask(Task *task);

  /*void addContinuousTask(ContinuousTask *newTask);

  void addCircledTask(CircledTask *newTask);

  void addTimeSpecifiedTask(TimeTask *newTask);*/

};

#endif //LISTTEST_TASKSMANAGER_H