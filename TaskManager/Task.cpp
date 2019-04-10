//
// Created by nikita on 2/16/19.
//

#include <iostream>
#include <catch2/catch.hpp>
#include "Task.h"

string getFromString(string &str) {
  string name;
  name.resize(str.size() - 2);
  bool lastSpace = false, nameFilled = false;
  unsigned i, j = 0;
  for (i = 0; i < str.size() && !nameFilled; i++) {
    if (str[i] == ' ') {
      if (lastSpace) {
        name[j++] = ' ';
        lastSpace = false;
      } else {
        lastSpace = true;
      }
    } else {
      if (lastSpace) {
        if (str[i] == ';') {
          nameFilled = true;
        } else {
          throw logic_error("some err");
        }
      } else {
        name[j++] = str[i];
      }
    }
  }
  name.resize(j);
  str = str.substr(i);
  return name;
}

string putToString(const string &str) {
  string res;
  res.resize(str.size() * 2 + 2);
  unsigned i = 0;
  for (const auto &c:str) {
    if (c == ' ') {
      res[i++] = ' ';
    }
    res[i++] = c;
  }
  res[i++] = ' ';
  res[i++] = ';';
  res.resize(i);
  return res;
}

void Task::fromString(string &str) {
  lastStr = str;
  unsigned i = 0;
  time_t time1 = 0;
  for (; i < 8; i++) {
    time1 += (unsigned long long) (str[i] & 255) * (1ll << 8ll * i);
  }
  creationTime = chrono::system_clock::from_time_t(time1);
  type = TaskType(str[8]);
  str = str.substr(9);
  switch (type) {
    case TaskType::None:
      break;
    case TaskType::Common:
      break;
    case TaskType::Continuous:
      start.setString(str);
      end.setString(str);
      break;
    case TaskType::Circled:
      start.setString(str);
      period = *(reinterpret_cast<const int *>(str.data()));
      str = str.substr(sizeof(period));
      break;
    case TaskType::DateSpecified:
      break;
  }
  name = getFromString(str);
  comment = getFromString(str);
  tags.clear();
  while(!str.empty()){
    tags.insert(getFromString(str));
  }
}

string Task::toString() const {
  return lastStr;
}

void Task::setList(List *list) {
  if (list != nullptr) {
    myList = list;
    myList->add(toString());
  }
}

Task::Task(TaskType type, const string &name, const string &comment) : creationTime(chrono::system_clock::now()),
                                                                       name(name), comment(comment), type(type) {
  updateLastStr();
}

Task::Task(const Task &second) : creationTime(second.creationTime), name(second.name), comment(second.comment),
                                 type(second.type) {
  updateLastStr();
}

Task::Task(const string &str) {
  string str1 = str;
  fromString(str1);
}

Task::operator string() const {
  return toString();
}

bool Task::operator==(const Task &second) const {
  return type == second.type && name == second.name && comment == second.comment;
}

void Task::updateLastStr() {
  string res;
  res.resize(9);
  time_t time1 = chrono::system_clock::to_time_t(creationTime);
  for (unsigned i = 0; i < 8; i++) {
    res[i] = char(time1 >> (8ll * i) & 255);
  }
  res[8] = char(type);
  switch (type) {
    case TaskType::None:
      break;
    case TaskType::Common:
      break;
    case TaskType::Continuous:
      res += start.getString();
      res += end.getString();
      break;
    case TaskType::Circled:
      res += start.getString();
      res += string(reinterpret_cast<const char *>(&period), sizeof(period));
      break;
    case TaskType::DateSpecified:
      break;
  }
  res += putToString(name) + putToString(comment);
  for(const auto &tag:tags){
    res += putToString(tag);
  }
  if (lastStr != res) {
    lastStr = res;
    if (myList != nullptr) {
      myList->replace(lastStr, res);
    }
    lastStr = res;
  }
}

string Task::getName() const {
  return name;
}

string Task::getComment() const {
  return comment;
}

void Task::setName(const string &n_name) {
  name = n_name;
  updateLastStr();
}

void Task::setComment(const string &n_comment) {
  comment = n_comment;
  updateLastStr();
}

bool Task::operator>(const Task &second) const {
  return lastStr > second.lastStr;
}

void Task::removeFromList() {
  if (myList != nullptr) {
    myList->remove(toString());
    myList = nullptr;
  }
}

Task::Task(const chrono::time_point<chrono::system_clock> &creationTime, TaskType type, const string &name,
           const string &comment) : creationTime(creationTime), name(name), comment(comment), type(type) {
  updateLastStr();
}

chrono::time_point<chrono::system_clock> Task::getCreationTime() const {
  return creationTime;
}

Task::Task() {
  updateLastStr();
}

Task::TaskType Task::getType() const {
  return type;
}

void Task::setType(Task::TaskType type) {
  this->type = type;
  updateLastStr();
}

Task::Date Task::getStart() const {
  if (type == TaskType::Continuous || type == TaskType::Circled) {
    return start;
  } else {
    throw logic_error("start in " + stringType() + " is senseless");
  }
}

Task::Date Task::getEnd() const {
  if (type == TaskType::Continuous) {
    return end;
  } else {
    throw logic_error("end in " + stringType() + " is senseless");
  }
}

int Task::getPeriod() const {
  if (type == TaskType::Circled) {
    return period;
  } else {
    throw logic_error("period in " + stringType() + " is senseless");
  }
}

void Task::setStart(Task::Date start) {
  if (type == TaskType::Continuous || type == TaskType::Circled) {
    this->start = start;
    updateLastStr();
  } else {
    throw logic_error("start in " + stringType() + " is senseless");
  }
}

void Task::setEnd(Task::Date end) {
  if (type == TaskType::Continuous) {
    this->end = end;
    updateLastStr();
  } else {
    throw logic_error("end in " + stringType() + " is senseless");
  }
}

void Task::setPeriod(int period) {
  if (type == TaskType::Circled) {
    this->period = period;
    updateLastStr();
  } else {
    throw logic_error("period in " + stringType() + " is senseless");
  }
}

string Task::stringType() const {
  switch (type) {
    case TaskType::None:
      return "None";
    case TaskType::Common:
      return "Common";
    case TaskType::Continuous:
      return "Continuous";
    case TaskType::Circled:
      return "Circled";
    case TaskType::DateSpecified:
      return "DateSpecified";
  }
}

Task::Task(const string &name, const string &comment) : creationTime(chrono::system_clock::now()),
                                                        name(name), comment(comment), type(TaskType::Common) {
  updateLastStr();
}

Task::Task(const chrono::time_point<chrono::system_clock> &creationTime, const string &name, const string &comment)
    : creationTime(creationTime), name(name), comment(comment), type(TaskType::Common) {
  updateLastStr();
}

vector<string> Task::getTags() const {
  return vector<string>(tags.begin(), tags.end());
}

void Task::addTag(const string &tag) {
  tags.insert(tag);
}

void Task::removeTag(const string &tag) {
  auto it = tags.find(tag);
  if (it == tags.end()) {
    throw logic_error(tag + " is not in tags list");
  }
  tags.erase(it);
}
