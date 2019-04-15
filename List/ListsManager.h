//
// Created by nikita on 3/8/19.
//
#ifndef LISTTEST_LISTSMANAGER_H
#define LISTTEST_LISTSMANAGER_H

#include "List.h"
class MEGADirectory;
class ListsManager {
  map<string, List *> lists; // TODO: replace with smart pointers
  bool saving = false, autosave = true, forceOpen = false;
  filesystem::path localDir;

  void saveList(map<string, List*>::iterator it);

  void closeList(map<string, List*>::iterator it, bool save, bool removeFromList = true);

  List &addList(const string &name, const string &password, bool forceOpen, bool decrypt);

public:

  ~ListsManager();

  void forceOpenLists(bool forceOpen = true);

  List &addEncryptedList(const string &name, const string &password, bool forceOpen = false);

  List &addList(const string &name, bool forceOpen = false);

  void autosaving(bool autosave = true);

  void closeList(const string &name);

  void saveList(const string &name);

  void setSavingDir(const filesystem::path &dir, bool clearDir = false);

  void resetSavingDir();

  void setPassword(const string &name, const string &password);

  void setPassword(const string &name, const string &publicPassword, const string &privatePassword);

  void removePassword(const string &name);

  void setRemoteDir(MEGADirectory *dir);

  void resetRemoteDir();

  List &getList(const string &name);

  List &operator[](const string &name);

  void saveAll();
};

#endif //LISTTEST_LISTSMANAGER_H