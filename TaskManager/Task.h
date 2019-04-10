//
// Created by nikita on 2/16/19.
//
#ifndef LISTTEST_TASK_H
#define LISTTEST_TASK_H

#include "../List/List.h"

class Task {
public:
  struct Date {
    int year, month, day;

    bool operator==(const Date &second) const {
      return year == second.year && month == second.month && day == second.day;
    }

    void setString(string &str) {
      const char *data = str.data();
      year = *(reinterpret_cast<const int *>(data));
      data += sizeof(year);
      month = *(reinterpret_cast<const int *>(data));
      data += sizeof(month);
      day = *(reinterpret_cast<const int *>(data));
      str = str.substr(sizeof(year) + sizeof(month) + sizeof(day));
    }

    string getString() const {
      return string(reinterpret_cast<const char *>(&year), sizeof(year)) +
             string(reinterpret_cast<const char *>(&month), sizeof(month)) +
             string(reinterpret_cast<const char *>( &day), sizeof(day));
    }
  };

private:
  List *myList = nullptr;
  string lastStr;
  chrono::time_point<chrono::system_clock> creationTime, startTime;
  set<string> tags;
  string name, comment;
  Date start, end;
  int period;
  enum class TaskType : unsigned {
    None, Common, Continuous, Circled, DateSpecified
  };
  TaskType type = TaskType::None;

  void updateLastStr();

  string stringType() const;

public:
  Task();

  virtual ~Task() = default;

  Task(const chrono::time_point<chrono::system_clock> &creationTime, TaskType type, const string &name,
       const string &comment);

  Task(const chrono::time_point<chrono::system_clock> &creationTime, const string &name, const string &comment);

  Task(TaskType type, const string &name, const string &comment);

  Task(const string &name, const string &comment);

  Task(const Task &second);

  virtual void fromString(string &str);

  virtual string toString() const;

  explicit Task(const string &str);

  explicit operator string() const;

  void setList(List *list);

  void removeFromList();

  virtual bool operator==(const Task &second) const;

  bool operator>(const Task &second) const; // TODO: make test

  TaskType getType() const;

  void setType(TaskType type);

  string getName() const;

  string getComment() const;

  chrono::time_point<chrono::system_clock> getCreationTime() const;

  void setName(const string &name);

  void setComment(const string &comment);

  Date getStart() const;

  Date getEnd() const;

  int getPeriod() const;

  void setStart(Date start);

  void setEnd(Date end);

  void setPeriod(int period);

  vector<string> getTags() const;

  void addTag(const string &tag);

  void removeTag(const string &tag);
};

#endif //LISTTEST_TASK_H