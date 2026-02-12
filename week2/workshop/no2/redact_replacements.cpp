#include "redact_replacements.h"
#include "dictionary.h"
#include <cstddef>
#include <ctype.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// register the pair of key and value
// true if reading is all success
bool TextRedactor::read_replacements(std::string file_name) {
  // open file stream
  std::ifstream file_input{file_name};
  if (file_input.fail()) {
    std::cerr << "Cannot open file.\n";
    return false;
  }

  std::string line = "";
  int i = 0;

  // get each line
  while (std::getline(file_input, line)) {
    if (line.empty())
      continue;

    size_t position = line.find('|');

    if (position != std::string::npos) {
      std::string key = line.substr(0, position);
      std::string value = line.substr(position + 1);

      // deleting the space that I got from the previous reading
      key.erase(key.find_last_not_of(" ") + 1);
      value.erase(value.find_last_not_of(" "));

      // add to the array finally
      replacements_.add(key, value);
    }
  }
  return true;
}

bool is_date(std::string word) {
  if (!isdigit(word[0]))
    return false;
  if (word.length() > 10 || word.length() < 8)
    return false;
  bool A = ((word[2] == '/' || word[2] == '-') &&
            (word[5] == '-' || word[5] == '/'));

  return A;
}

// change all dates to "DATE_HERE"
std::string TextRedactor::redact_dates(std::string text) const {
  std::istringstream iss_text{text};
  std::string new_text;
  std::string line;

  while (std::getline(iss_text, line)) {

    std::istringstream iss_line{line};
    std::string word;
    std::string new_line;
    bool is_first{true};

    while (iss_line >> word) {
      if (is_date(word)) {
        word = "DATE_HERE";
      }

      if (!is_first) {
        new_line += " ";
      }

      new_line += word;
      is_first = false;
    }
    new_text += new_line;
  }

  return new_text;
}

// replace all numbers to "XXX"
std::string TextRedactor::redact_numbers(std::string text) const {
  std::string result = "";
  size_t i = 0;

  while (i < text.length()) {
    // Check if the current character is a digit
    if (std::isdigit(static_cast<unsigned char>(text[i]))) {
      // Replace a sequence of digits with a single "XXX"
      result += "XXX";

      // Skip all consecutive digits
      while (i < text.length() &&
             std::isdigit(static_cast<unsigned char>(text[i]))) {
        i++;
      }
    } else {
      // Copy non-digit characters as-is
      result += text[i];
      i++;
    }
  }
  return result;
}

// change all keys to values
std::string TextRedactor::redact_replacements(std::string text) const {
  // go through all key
  for (size_t i = 0; i < replacements_.size_; i++) {
    std::string key = replacements_.pairs_[i].key;
    std::string value = replacements_.get(key);

    if (key.empty()) {
      continue;
    }

    size_t pos = text.find(key);

    // go through all sentence
    while (pos != std::string::npos) {
      text.replace(pos, key.length(), value);
      pos = text.find(key, pos + value.length());
    }
  }

  return text;
}

// condition 1
std::string TextRedactor::redact1(std::string text) const {
  text = redact_replacements(text);
  text = redact_dates(text);
}

// condition 2
std::string TextRedactor::redact2(std::string text) const {
  text = redact_replacements(text);
  text = redact_numbers(text);
}

// condition 3
std::string TextRedactor::redact3(std::string text) const {
  text = redact_replacements(text);
}

// condition 4
std::string TextRedactor::redact4(std::string text) const {
  text = redact_replacements(text);
  text = redact_dates(text);
  text = redact_numbers(text);
  return text;
}