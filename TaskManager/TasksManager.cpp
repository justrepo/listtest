//
// Created by nikita on 2/15/19.
//

#include "TasksManager.h"

TasksManager::TasksManager(ListsManager &manager) {

  tasks = set<pair<Task *, ListType>, function<bool(pair<Task *, ListType>, pair<Task *, ListType>)>>(
      [](pair<Task *, ListType> first, pair<Task *, ListType> second) {
        return first.first->operator>(*(second.first));
      });
  lists[0] = &manager.addList("removed");
  lists[1] = &manager.addList("completed");
  lists[2] = &manager.addList("bunch");
  lists[3] = &manager.addList("continuous");
  lists[4] = &manager.addList("circled");
  lists[5] = &manager.addList("dateSpecified");
  for (int i = 0; i < 6; i++) {
    auto list = lists[i]->getValues();
    for (const auto &str:list) {
      //int type = str[0];
      Task *task = new Task(str);
      /*switch (type) {
        case Task::TaskType:
          task = new Task(str);
          break;
        case ContinuousTask::ContinuousTaskType:
          task = new ContinuousTask(str);
          break;
        default:
          task = nullptr;
          break;
      }*/
      tasks.insert({task, ListType(i)});
      typedTasks[i].push_back(task);
      task->setList(lists[i]);
    }

  }
}

vector<Task *> TasksManager::getCompleted() {
  return vector<Task *>(typedTasks[Completed].begin(), typedTasks[Completed].end());
}

vector<Task *> TasksManager::getRemoved() {
  return vector<Task *>(typedTasks[Removed].begin(), typedTasks[Removed].end());
}

vector<Task *> TasksManager::getBunch() {
  return vector<Task *>(typedTasks[Bunch].begin(), typedTasks[Bunch].end());
}

/*vector<CircledTask *> TasksManager::getCircled() {
  auto &list = typedTasks[Circled];
  auto resSize = list.size();
  unsigned i = 0;
  vector<CircledTask *> result(resSize);
  for (auto item:list) {
    result[i++] = dynamic_cast<CircledTask *>(item);
  }
  return result;
}

vector<TimeTask *> TasksManager::getTimeSpecified() {
  auto &list = typedTasks[TimeSpecified];
  auto resSize = list.size();
  unsigned i = 0;
  vector<TimeTask *> result(resSize);
  for (auto item:list) {
    result[i++] = dynamic_cast<TimeTask *>(item);
  }
  return result;
}*/

void TasksManager::addTask(Task *newTask) {
  addTaskToList(newTask, Bunch);
}

void TasksManager::completeTask(Task *task) {
  removeTaskFromList(task);
  addTaskToList(task, Completed);
}

void TasksManager::removeTask(Task *task) {
  removeTaskFromList(task);
  addTaskToList(task, Removed);
}

/*void TasksManager::addCircledTask(CircledTask *newTask) {
  addTaskToList(newTask, Circled);
}

void TasksManager::addTimeSpecifiedTask(TimeTask *newTask) {
  addTaskToList(newTask, TimeSpecified);
}*/

void TasksManager::addTaskToList(Task *task, TasksManager::ListType type) {
  if (tasks.insert({task, type}).second) {
    typedTasks[type].push_back(task);
    task->setList(lists[type]);
  } else {
    throw logic_error("task already added");
  }
}

void TasksManager::removeTaskFromList(Task *task) {
  auto it = tasks.find({task, Bunch});
  if (it != tasks.end()) {
    auto &list = typedTasks[(*it).second];
    tasks.erase(it);
    auto it1 = find(list.begin(), list.end(), task);
    if (it1 != list.end()) {
      list.erase(it1);
    }
    task->removeFromList();
  }
}

TasksManager::~TasksManager() {
  for (auto i:tasks) {
    delete i.first;
  }
}

/*
vector<ContinuousTask *> TasksManager::getDateSpecified() {
  auto &list = typedTasks[DateSpecified];
  auto resSize = list.size();
  unsigned i = 0;
  vector<ContinuousTask *> result(resSize);
  for (auto item:list) {
    result[i++] = dynamic_cast<ContinuousTask *>(item);
  }
  return result;
}

void TasksManager::addContinuousTask(ContinuousTask *newTask) {
  addTaskToList(newTask, DateSpecified);
}*/