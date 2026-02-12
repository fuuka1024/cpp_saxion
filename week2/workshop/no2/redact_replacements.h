#include "dictionary.h"
#include <fstream>
#include <iostream>

struct TextRedactor {
  // register the pair of key and value
  // true if reading is all success
  bool read_replacements(std::string file_name);

  // replace all dates to "DATE_HERE"
  // replace1
  std::string redact_dates(std::string text) const;

  // replace all numbers to "XXX"
  // replace2
  std::string redact_numbers(std::string text) const;

  // replace all keys to values
  // replace3
  std::string redact_replacements(std::string text) const;

  // combining above
  std::string redact1(std::string text) const;
  std::string redact2(std::string text) const;
  std::string redact3(std::string text) const;
  std::string redact4(std::string text) const;

  // available path to Dictionary struct
  Dictionary replacements_{};
};
