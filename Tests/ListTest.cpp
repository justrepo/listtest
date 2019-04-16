//
// Created by nikita on 4/16/19.
//
#include "ListTest.h"

ListTest::ListTest(shared_ptr<List> newList) : list(newList) {}

void ListTest::setList(shared_ptr<List> newList) {
  list = newList;
  state.clear();
}

void ListTest::fill(const set<string> &names) {
  for (const auto &name:names) {
    list->add(name);
    state.insert(name);
  }
}

void ListTest::replace(const string &before, const string &after) {
  state.erase(state.find(before));
  state.insert(after);
  list->replace(before, after);
}

void ListTest::add(const string &value) {
  state.insert(value);
  list->add(value);
}

void ListTest::add() {
  state.insert("");
  list->add();
}

void ListTest::remove(const string &value) {
  state.erase(state.find(value));
  list->remove(value);
}

set<string> ListTest::getListValues() const {
  return list->getValues();
}

set<string> ListTest::getExpectedState() const {
  return state;
}
