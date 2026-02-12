#include "dictionary.h"
#include <cstddef>

// true if there is the corresponding key to the given key
bool Dictionary::contains(std::string key) const {
  for (size_t i = 0; i < size_; i++) {
    if (pairs_[i].key == key) {
      return true;
    }
  }
  return false;
}

// add pair at the last of the array
void Dictionary::add(std::string key, std::string value) {
  if (contains(key)) {
    return;
  }

  pairs_[size_].key = key;
  pairs_[size_].value = value;

  size_++;
}

std::string Dictionary::get(std::string key) const {
  for (size_t i = 0; i < size_; i++) {
    if (pairs_[i].key == key) {
      return pairs_[i].value;
    }
  }
  return "";
}

size_t Dictionary::size() const { return size_; }

std::string Dictionary::key(size_t index) const {
  if (index >= size_) {
    return "";
  }
  return pairs_[index].key;
}