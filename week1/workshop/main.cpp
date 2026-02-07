
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

bool is_empty_line(std::string line) {
  return line.find_first_not_of(" \t\n\v\f\r") == std::string::npos;
  ;
}

std::string change_filename(std::string filename) {

  // remove the extention
  size_t lastdot = filename.find(".txt");

  // if succeeded
  filename.replace(lastdot, filename.length(), ".clean");

  return filename;
}

std::string clean_line(std::string line) {

  // editing the file
  std::istringstream ss(line);
  std::string word;
  std::string clean_line = "";
  bool first = true;
  std::string punctuation = ",.:;-";

  if (is_empty_line(line)) {
    return "";
  }

  // analysis each line
  while (ss >> word) {
    bool is_punc =
        (word.length() == 1 && punctuation.find(word[0]) != std::string::npos);
    if (!first && !is_punc) {
      clean_line += " ";
    }
    clean_line += word;
    first = false;
  }

  return clean_line;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Failed to read a filename" << std::endl;
    return 1;
  }
  std::string filename = argv[1];

  // change filename
  std::string new_filename = change_filename(filename);

  // open file stream
  std::ifstream fin{filename};
  if (fin.fail()) {
    std::cerr << "Cannot open file.\n";
    return EXIT_FAILURE;
  }

  // open output file
  std::ofstream output_file{new_filename};

  std::string line = "";
  std::string nice_line = "";

  while (std::getline(fin, line)) {
    if (!is_empty_line(line)) {
      nice_line = clean_line(line);
    }
    output_file << nice_line << "\n"; // copy the extracted line
  }

  return 0;
}