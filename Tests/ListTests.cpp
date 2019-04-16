//
// Created by nikita on 1/31/19.
//

#include <catch2/catch.hpp>
#include "../List/ListsManager.h"
#include "ListTest.h"

set<string> getTestStrings() {
  set<string> names;
  string currName;
  for (int i = 0; i < 10; i++) {
    currName = "item" + to_string(i);
    names.insert(currName);
  }
  names.insert("i");
  names.insert("very long something");
  return names;
}

TEST_CASE("Unencrypted list without saving", "[list]") {
  ListsManager manager;
  ListTest test(manager.addList("name"));

  REQUIRE(test.getListValues() == test.getExpectedState());

  test.add();
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.remove("");
  test.add("text");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.remove("text");
  test.add("текст");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.remove("текст");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.fill(getTestStrings());
  REQUIRE(test.getExpectedState() == getTestStrings());
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.add("i");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.replace("item3", "some text");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.remove("item5");
  REQUIRE(test.getListValues() == test.getExpectedState());

  test.add("new str");
  REQUIRE(test.getListValues() == test.getExpectedState());
}


TEST_CASE("checking that list doesn't change after saving(? ? ?)", "[list]") {
  ListTest test;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    test = ListTest(manager.addList("name"));
    test.fill(getTestStrings());
    manager.saveList("name");
    REQUIRE(test.getListValues() == test.getExpectedState());
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto list1 = manager.addList("name");
    REQUIRE(list1->getValues() == test.getExpectedState());
  }
}
/*
TEST_CASE("autoSaving", "[list]") {
  set<string> state;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1, state);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkListInRightState(list1, state);
  }
}

TEST_CASE("disable autoSaving", "[list]") {
  set<string> state;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    manager.autoSaving(false);
    auto &list1 = manager.addList("name");
    fill(list1, state);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    REQUIRE(list1.getValues().empty());
  }
}

TEST_CASE("checking work after saving/loading", "[list]") {
  set<string> state;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1, state);
    add(list1, state);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkListInRightState(list1, state);
    replace(list1, state);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkListInRightState(list1, state);
    remove(list1, state);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkListInRightState(list1, state);
  }
}*/
/*
TEST_CASE("russian in file", "[list]") {
  set<string> names;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    names.insert("test");
    names.insert("тест");
    list1.add("test");
    list1.add("тест");
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    REQUIRE(list1.getValues() == names);
  }
}

TEST_CASE("parallel open", "[list]") {
  set<string> names, names1;
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name"), &list2 = manager.addList("name1");
    names.insert("tset");
    list1.add("tset");
    names1.insert("test1");
    list2.add("test1");
    names.insert("some other test");
    list1.add("some other test");
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name"), &list2 = manager.addList("name1");
    REQUIRE(list1.getValues() == names);
    REQUIRE(list2.getValues() == names1);
  }
}

TEST_CASE("open the same list", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    list1.add("test");
    REQUIRE(&(manager.addList("name")) == &list1);
    list1.add("test2");
  }
}

TEST_CASE("checking encryption", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "somepass");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", ""), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkListInRightState(list1);
  }
}

TEST_CASE("checking wrong password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "somepass");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somepass1"), Catch::Contains("wrong pass"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "short"), Catch::Contains("wrong pass"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "waaaaaaaay too long password for match"),
                        Catch::Contains("wrong pass"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkListInRightState(list1);
  }
}

TEST_CASE("checking short password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "s");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "s");
    checkListInRightState(list1);
  }
}

TEST_CASE("checking long password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "somerandomverylo[][ngstringfo234rpassp[42]hrase");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somerandomverylo[][ngstringfo234rpassp[42]hrase");
    checkListInRightState(list1);
  }
}


TEST_CASE("actions with encrypted list", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    manager.setPassword("name", "somepass");
    fillList(list1);
    add(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkAddInList(list1);
    replace(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkReplaceInList(list1);
    remove(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkRemoveFromList(list1);
  }
}

TEST_CASE("change password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    manager.setPassword("name", "somepass");
    fillList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somenewpass"), Catch::Contains("wrong pass"));
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somewrongpass"), Catch::Contains("wrong pass"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkListInRightState(list1);
    manager.setPassword("name", "somenewpass");
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somepass"), Catch::Contains("wrong pass"));
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somewrongpass"), Catch::Contains("wrong pass"));
    auto &list1 = manager.addEncryptedList("name", "somenewpass");
    checkListInRightState(list1);
  }
}

TEST_CASE("remove password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    manager.setPassword("name", "somepass");
    fillList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", "somewrongpass"), Catch::Contains("wrong pass"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkListInRightState(list1);
    manager.removePassword("name");
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkListInRightState(list1);
  }
}

TEST_CASE("checking two password encryption", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fill(list1);
    manager.setPassword("name", "writeonlypass", "somepass");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkListInRightState(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "writeonlypass");

    REQUIRE_THROWS_WITH(list1.getValues(), Catch::Contains("write"));
    REQUIRE_THROWS_WITH(list1.remove("item6"), Catch::Contains("write"));
    add(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkAddInList(list1);
  }
}*/

//TODO: two password test
//TODO: check changing number of passwords
//TODO: file corruption test
//TODO: check randomness of generating keys
//TODO: open list after crash