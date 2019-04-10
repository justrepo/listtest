//
// Created by nikita on 1/31/19.
//

#include <catch2/catch.hpp>
#include "../List/ListsManager.h"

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

void fillList(List &list) {
  for (const auto &i:getTestStrings()) {
    list.add(i);
  }
}

void checkFilledList(const List &list) {
  REQUIRE(list.getValues() == getTestStrings());
}

void replaceInList(List &list) {
  list.replace("item4", "new text");
}

void checkReplaceInList(const List &list) {
  auto names = getTestStrings();
  names.insert("new test");
  names.erase(names.find("item4"));
  names.insert("new text");
  REQUIRE(list.getValues() == names);
}

void addInList(List &list) {
  list.add("new test");
}

void checkAddInList(const List &list) {
  auto names = getTestStrings();
  names.insert("new test");
  REQUIRE(list.getValues() == names);
}

void removeFromList(List &list) {
  list.remove("item3");
}

void checkRemoveFromList(const List &list) {
  auto names = getTestStrings();
  names.erase(names.find("item4"));
  names.insert("new text");
  names.insert("new test");
  names.erase(names.find("item3"));
  REQUIRE(list.getValues() == names);
}

TEST_CASE("Unencrypted list without saving", "[list]") {
  ListsManager manager;
  set<string> values;
  auto &list1 = manager.addList("name");

  REQUIRE(list1.getValues().empty());

  list1.add();
  values.insert("");
  REQUIRE(list1.getValues().size() == 1);
  REQUIRE(list1.getValues() == values);

  list1.remove("");
  list1.add("text");
  values.clear();
  values.insert("text");
  REQUIRE(list1.getValues().size() == 1);
  REQUIRE(list1.getValues() == values);

  list1.remove("text");
  list1.add("текст");
  values.clear();
  values.insert("текст");
  REQUIRE(list1.getValues().size() == 1);
  REQUIRE(list1.getValues() == values);

  list1.remove("текст");
  REQUIRE(list1.getValues().empty());

  values = getTestStrings();
  fillList(list1);
  checkFilledList(list1);

  list1.add("i");
  REQUIRE(list1.getValues() == values);

  values.erase(values.find("item3"));
  values.insert("some text");
  list1.replace("item3", "some text");
  REQUIRE(list1.getValues() == values);

  values.erase(values.find("item5"));
  list1.remove("item5");
  REQUIRE(list1.getValues() == values);

  values.insert("new str");
  list1.add("new str");
  REQUIRE(list1.getValues() == values);
}


TEST_CASE("checking that list doesn't change after saving(? ? ?)", "[list]") {
  auto names = getTestStrings();
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.saveList("name");
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkFilledList(list1);
  }
}

TEST_CASE("autosaving", "[list]") {
  auto names = getTestStrings();
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkFilledList(list1);
  }
}

TEST_CASE("disable autosaving", "[list]") {
  auto names = getTestStrings();
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    manager.autosaving(false);
    auto &list1 = manager.addList("name");
    fillList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    REQUIRE(list1.getValues().empty());
  }
}

TEST_CASE("checking work after saving/loading", "[list]") {
  auto names = getTestStrings();
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    addInList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkAddInList(list1);
    replaceInList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkReplaceInList(list1);
    removeFromList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkRemoveFromList(list1);
  }
}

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
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    REQUIRE_THROWS_WITH(manager.addEncryptedList("name", ""), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkFilledList(list1);
  }
}

TEST_CASE("checking wrong password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "somepass");
    checkFilledList(list1);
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
    checkFilledList(list1);
  }
}

TEST_CASE("checking short password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "s");
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "s");
    checkFilledList(list1);
  }
}

TEST_CASE("checking long password", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "somerandomverylo[][ngstringfo234rpassp[42]hrase");
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somerandomverylo[][ngstringfo234rpassp[42]hrase");
    checkFilledList(list1);
  }
}


TEST_CASE("actions with encrypted list", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    manager.setPassword("name", "somepass");
    fillList(list1);
    addInList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkAddInList(list1);
    replaceInList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkReplaceInList(list1);
    removeFromList(list1);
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
    checkFilledList(list1);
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
    checkFilledList(list1);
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
    checkFilledList(list1);
    manager.removePassword("name");
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    auto &list1 = manager.addList("name");
    checkFilledList(list1);
  }
}

TEST_CASE("checking two password encryption", "[list]") {
  {
    ListsManager manager;
    manager.setSavingDir("lists", true);
    auto &list1 = manager.addList("name");
    fillList(list1);
    manager.setPassword("name", "writeonlypass", "somepass");
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkFilledList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "writeonlypass");

    REQUIRE_THROWS_WITH(list1.getValues(), Catch::Contains("write"));
    REQUIRE_THROWS_WITH(list1.remove("item6"), Catch::Contains("write"));
    addInList(list1);
  }
  {
    ListsManager manager;
    manager.setSavingDir("lists");
    REQUIRE_THROWS_WITH(manager.addList("name"), Catch::Contains("encrypted"));
    auto &list1 = manager.addEncryptedList("name", "somepass");
    checkAddInList(list1);
  }
}

//TODO: two password test
//TODO: check changing number of passwords
//TODO: file corruption test
//TODO: check randomness of generating keys
//TODO: open list after crash