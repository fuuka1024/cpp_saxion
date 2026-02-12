#include "dictionary.h"
#include <cstddef>

bool Dictionary::contains(std::string key) {
  for (size_t i = 0; i < size_; i++) {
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
  for (size_t i = 0; i < size_; i++) {
    if (pairs_[i].key == key) {
      return pairs_[i].value;
    }
  }
  return "";
}

size_t Dictionary::size() { return size_; }

std::string Dictionary::key(size_t index) {
  if (index >= size_) {
    return "";
  }
  return pairs_[index].key;
}