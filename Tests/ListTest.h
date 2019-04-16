//
// Created by nikita on 4/16/19.
//
#ifndef LISTTEST_LISTTEST_H
#define LISTTEST_LISTTEST_H

#include "../List/List.h"

class ListTest {
  set<string> state;
  shared_ptr<List> list;
public:
  explicit ListTest(shared_ptr<List> newList);

  ListTest() = default;

  void setList(shared_ptr<List> newList);

  void fill(const set<string> &names);

  void replace(const string &before, const string &after);

  void add(const string &value);

  void add();

  void remove(const string &value);

  set<string> getListValues() const;

  set<string> getExpectedState() const;
};

#endif //LISTTEST_LISTTEST_H