#ifndef INCLUDED_SOMETHING_H
#define INCLUDED_SOMETHING_H
#include <array>
#include <cstddef>
#include <string>

struct KeyValue {
  std::string key;
  std::string value;
};

struct Dictionary {
  int capacity_{100};
  std::array<KeyValue, 100> pairs_{};
  size_t size_{0}; // currently

  void add(std::string key, std::string value);
  bool contains(std::string key) const;
  std::string get(std::string key) const;
  size_t size() const;
  std::string key(size_t index) const;
};

#endif