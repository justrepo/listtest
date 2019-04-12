//
// Created by nikita on 12/3/18.
//

#ifndef LISTTEST_LIST_H
#define LISTTEST_LIST_H

typedef unsigned char Byte;

#include <unistd.h>
#include <pwd.h>
#include <fstream>
#include <vector>
#include <filesystem>
#include <set>

#include <cryptopp/eccrypto.h>
#include <cryptopp/osrng.h>
#include <cryptopp/gcm.h>
#include <cryptopp/base64.h>
#include <cryptopp/oids.h>

using namespace std;
using namespace CryptoPP;

class List {
  ECIES<ECP>::Encryptor twoEncryptor;
  GCM<AES>::Encryption oneEncryption;

  string key, key1, key2;

  bool encrypted = false, two = false, writeOnly = false;

  set<string> values;
public:
  string setPassword(const string &newPublicPassword, const string &newPrivatePassword);

  string setPassword(const string &newPassword);

  void decryptFromStream(istream &file, const string &password, const string &keyString);

  void loadFromStream(istream &file);

  void removePassword();

  void saveToStream(ostream &file);

  void add(const string &value = string());

  void replace(const string &before, const string &after);

  void remove(const string &name);

  void clear();

  set<string> getValues() const;
};

#endif //LISTTEST_LIST_H