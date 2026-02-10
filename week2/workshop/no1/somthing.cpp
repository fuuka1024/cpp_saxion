#include "somthing.h"

bool Dictionary::contains(std::string key) {
  for (int i = 0; i < size_; i++) {
    if (pairs_[i].key == key) {
      return true;
    }
  }
  return false;
}

void Dictionary::add(std::string key, std::string value) {
  if (contains(key)) {
    return;
  }

  pairs_[size_].key = key;
  pairs_[size_].value = value;

  size_++;
}

std::string Dictionary::get(std::string key) {
  KeyValue keyvalue;
  keyvalue.key = key;
  return keyvalue.value;
}
size_t Dictionary::size();
std::string Dictionary::key(int index);