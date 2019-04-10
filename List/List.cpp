#pragma clang diagnostic push
#pragma ide diagnostic ignored "bugprone-unused-raii"
//
// Created by nikita on 12/3/18.
//
#ifdef ENABLE_TEST

#include <catch2/catch.hpp>

#endif

#include "List.h"

static AutoSeededRandomPool randomPool;

string toBase64(const string &text) {
  string result;
  StringSource(text, true, new Base64Encoder(new StringSink(result), false));
  return result;
}

string fromBase64(const string &text) {
  string result;
  StringSource(text, true, new Base64Decoder(new StringSink(result)));
  return result;
}

vector<Byte> hashSHA256(const string &text) {
  vector<Byte> result(32);
  static SHA256 hash;
  StringSource(text, true, new HashFilter(hash, new ArraySink(result.data(), result.size())));
  return result;
}

string encryptAES_ECB(const vector<Byte> &key, const string &text) {
  string result;
  ECB_Mode<AES>::Encryption encryption(key.data(), key.size());
  StringSource(text, true, new StreamTransformationFilter(encryption, new StringSink(result)));
  return toBase64(result);
}

string decryptAES_ECB(const vector<Byte> &key, const string &text) {
  string result;
  ECB_Mode<AES>::Decryption decryption(key.data(), key.size());
  StringSource(fromBase64(text), true, new StreamTransformationFilter(decryption, new StringSink(result)));
  return result;
}

string encryptAES_GCM(GCM<AES>::Encryption oneEncryption, const string &text) {
  string result;
  StringSource(text, true, new AuthenticatedEncryptionFilter(oneEncryption, new StringSink(result)));
  return toBase64(result);
}

string decryptAES_GCM(GCM<AES>::Decryption oneDecryption, const string &text) {
  static const unsigned TAG_SIZE = GCM<AES>::Decryption().TagSize();
  string rawText = fromBase64(text), result;
  if (rawText.size() < TAG_SIZE) {
    throw runtime_error("decrypting text doesn't contain MAC");
  }
  AuthenticatedDecryptionFilter filter(oneDecryption, new StringSink(result),
                                       AuthenticatedDecryptionFilter::MAC_AT_BEGIN);
  filter.Put((Byte *) rawText.substr(rawText.size() - TAG_SIZE).data(), TAG_SIZE);
  filter.Put((Byte *) rawText.substr(0, rawText.size() - TAG_SIZE).data(), rawText.size() - TAG_SIZE);
  return result;
}

string encryptECIES(const ECIES<ECP>::Encryptor &twoEncryptor, const string &text) {
  string result;
  StringSource(text, true,
               new PK_EncryptorFilter(randomPool, twoEncryptor, new StringSink(result)));
  return toBase64(result);
}

string decryptECIES(const ECIES<ECP>::Decryptor &twoDecryptor, const string &text) {
  string result;
  StringSource(fromBase64(text), true, new PK_DecryptorFilter(randomPool, twoDecryptor, new StringSink(result)));
  return result;
}

void generateECIESKey(ECIES<ECP>::Encryptor &twoEncryptor, ECIES<ECP>::Decryptor &twoDecryptor) {
  twoDecryptor.AccessKey().GenerateRandom(randomPool,
                                          MakeParameters(CryptoPP::Name::GroupOID(), CryptoPP::ASN1::secp256r1()));
  twoEncryptor.AccessMaterial().AssignFrom(twoDecryptor.GetMaterial());
}

pair<string, string> generateAESKeyAndIV() {
  string key;
  key.resize(AES::MAX_KEYLENGTH);
  randomPool.GenerateBlock((Byte *) key.data(), key.size());

  string IV;
  IV.resize(AES::BLOCKSIZE);
  randomPool.GenerateBlock((Byte *) IV.data(), IV.size());
  return {key, IV};
}

void setGCMKeyAndIV(const pair<string, string> &keyAndIV, GCM<AES>::Encryption &oneEncryption,
                    GCM<AES>::Decryption &oneDecryption) {
  oneDecryption.SetKeyWithIV((Byte *) keyAndIV.first.data(), keyAndIV.first.size(), (Byte *) keyAndIV.second.data(),
                             keyAndIV.second.size());
  oneEncryption.SetKeyWithIV((Byte *) keyAndIV.first.data(), keyAndIV.first.size(), (Byte *) keyAndIV.second.data(),
                             keyAndIV.second.size());
}

void setGCMKeyAndIV(const pair<string, string> &keyAndIV, GCM<AES>::Encryption &oneEncryption) {
  oneEncryption.SetKeyWithIV((Byte *) keyAndIV.first.data(), keyAndIV.first.size(), (Byte *) keyAndIV.second.data(),
                             keyAndIV.second.size());
}

string generateRandomString(int maxSize) {
  static string possible =
      "0123456789"
      "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
      "abcdefghijklmnopqrstuvwxyz"
      "~`!@#$%^&*()_+|\\{}[]:\";'<>?,./";
  randomPool.Shuffle(possible.begin(), possible.end());
  int size = randomPool.GenerateByte() % maxSize;
  string ans(possible.begin(), possible.begin() + size);
  return ans;
}

#ifdef ENABLE_TEST

TEST_CASE("ECB encryption test", "[encryption]") {
  string str;
  vector<Byte> key(32);

  for (int i = 0; i < 10; i++) {
    key = hashSHA256(generateRandomString(32));
    for (int j = 0; j < 10; j++) {
      str = generateRandomString(64);
      REQUIRE(str == decryptAES_ECB(key, encryptAES_ECB(key, str)));
    }
  }
}

TEST_CASE("GCM encryption test", "[encryption]") {
  string str;
  GCM<AES>::Encryption oneEncryption;
  GCM<AES>::Decryption oneDecryption;

  for (int i = 0; i < 10; i++) {
    setGCMKeyAndIV(generateAESKeyAndIV(), oneEncryption, oneDecryption);
    for (int j = 0; j < 10; j++) {
      str = generateRandomString(64);
      REQUIRE(str == decryptAES_GCM(oneDecryption, encryptAES_GCM(oneEncryption, str)));
    }
  }
}

TEST_CASE("ECIES encryption test", "[encryption]") {
  string str;
  ECIES<ECP>::Decryptor twoDecryptor;
  ECIES<ECP>::Encryptor twoEncryptor;

  for (int i = 0; i < 10; i++) {
    generateECIESKey(twoEncryptor, twoDecryptor);
    for (int j = 0; j < 10; j++) {
      str = generateRandomString(64);
      REQUIRE(str == decryptECIES(twoDecryptor, encryptECIES(twoEncryptor, str)));
    }
  }
}

#endif

void List::saveToFile(ofstream &file) { // TODO: make documentation
  for (const auto &i:values) {
    if (encrypted && !writeOnly) {
      if (two) {
        file << encryptECIES(twoEncryptor, i) << endl;
      } else {
        file << encryptAES_GCM(oneEncryption, i) << endl;
      }
    } else {
      file << i << endl;
    }
  }
}

void List::add(const string &value) {
  if (writeOnly) {
    values.insert(encryptECIES(twoEncryptor, value));
  } else {
    values.insert(value);
  }
}

void List::replace(const string &before, const string &after) {
  if (writeOnly) {
    throw logic_error("list is write only");
  } else {
    if (before != after) {
      remove(before);
      add(after);
    }
  }
}

void List::remove(const string &name) {
  if (writeOnly) {
    throw logic_error("list is write only");
  } else {
    auto it = values.find(name);
    if (it == values.end()) {
      throw logic_error(name + " is not in list");
    }
    values.erase(it);
  }
}

set<string> List::getValues() const {
  if (writeOnly) {
    throw logic_error("list is write only");
  } else {
    return set<string>(values);
  }
}

string List::setPassword(const string &n_publicPassword, const string &n_privatePassword) {
  if (!encrypted || !two) {
    ECIES<ECP>::Decryptor twoDecryptor;
    generateECIESKey(twoEncryptor, twoDecryptor);

    StringSink sink(key1);
    twoEncryptor.GetKey().Save(sink);

    StringSink sink1(key2);
    twoDecryptor.GetKey().Save(sink1);
    two = encrypted = true;
  }
  return encryptAES_ECB(hashSHA256(n_publicPassword), key1) + '\n' +
         encryptAES_ECB(hashSHA256(n_privatePassword), key2);
}

string List::setPassword(const string &n_password) {
  if (!encrypted || two) {
    GCM<AES>::Decryption oneDecryption;
    auto keyAndIV = generateAESKeyAndIV();
    setGCMKeyAndIV(keyAndIV, oneEncryption);
    two = false;
    encrypted = true;
    key = toBase64(keyAndIV.first) + ' ' + toBase64(keyAndIV.second);
  }
  return encryptAES_ECB(hashSHA256(n_password), key);
}

void List::decryptFromFile(ifstream &file, const string &password, const string &keyString) {
  if (!keyString.empty()) {
    ECIES<ECP>::Decryptor twoDecryptor;
    GCM<AES>::Decryption oneDecryption;
    vector<Byte> pass = hashSHA256(password);
    auto it = keyString.find('\n');
    if (it == string::npos) {
      string key;
      try {
        key = decryptAES_ECB(pass, keyString);
      } catch (CryptoPP::Exception &e) {
        throw logic_error("wrong password or error in key file");
      }
      auto space = key.find(' ');
      if (space != string::npos) {
        setGCMKeyAndIV({fromBase64(key.substr(0, space)), fromBase64(key.substr(space + 1))}, oneEncryption,
                       oneDecryption);
        this->key = key;
      } else {
        throw logic_error("error in key file");
      }
    } else {
      try {
        string realKey = decryptAES_ECB(pass, keyString.substr(0, it));
        StringSource source1(realKey, true);
        twoEncryptor.AccessKey().Load(source1);
        key1.clear();
        key2.clear();
        StringSink sink(key1);
        twoEncryptor.GetKey().Save(sink);
        writeOnly = true;
      } catch (CryptoPP::Exception &e) {
        try {
          string realKey = decryptAES_ECB(pass, keyString.substr(it + 1));
          StringSource source1(realKey, true);
          twoDecryptor.AccessKey().Load(source1);
          twoEncryptor.AccessMaterial().AssignFrom(twoDecryptor.GetMaterial());
          key1.clear();
          key2.clear();
          StringSink sink(key1);
          twoEncryptor.GetKey().Save(sink);

          StringSink sink1(key2);
          twoDecryptor.GetKey().Save(sink1);
        } catch (CryptoPP::Exception &e1) {
          throw logic_error("wrong password or error in key file");
        }
      }
      two = true;
    }
    encrypted = true;
    try {
      values.clear();
      string a;
      getline(file, a);
      while (!(file.fail() || file.eof())) {
        if (writeOnly) {
          values.insert(a);
        } else {
          if (two) {
            values.insert(decryptECIES(twoDecryptor, a));
          } else {
            values.insert(decryptAES_GCM(oneDecryption, a));
          }
        }
        getline(file, a);
      }
    } catch (CryptoPP::Exception &e) {
      throw logic_error("wrong password or error in list or key file");
    }

  }
}

void List::removePassword() {
  encrypted = false;
}

void List::clear() {
  values.clear();
}

void List::loadFromFile(ifstream &file) {
  string a;
  getline(file, a);
  while (!(file.fail() || file.eof())) {
    values.insert(a);
    getline(file, a);
  }
}

#pragma clang diagnostic pop