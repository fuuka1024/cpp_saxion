#include "redact_replacements.h"
#include <fstream>
#include <sstream>
#include <vector>

int main(int argc, char *argv[]) {

  // specify the usage to the user
  if (argc < 3) {
    std::cerr << "Usage: " << argv[0]
              << " <input_file> <replacements_file> [-n] [-d]\n";
    return EXIT_FAILURE;
  }

  // using args[i] bc I could not use argv[i] bc of the original argv type which
  // is char not std::string
  std::vector<std::string> args(argv, argv + argc);

  std::string input_file = args[1];
  std::string replacement_file = args[2];

  TextRedactor tr{};
  bool replace_numbers_flag{true};
  bool replace_dates_flag{true};

  for (int i = 3; i < argc; i++) {
    if (args[i] == "-n")
      replace_numbers_flag = false;
    if (args[i] == "-d")
      replace_dates_flag = false;
  }

  if (!tr.read_replacements(replacement_file)) {
    std::cerr << "Error: Replacement file '" << replacement_file
              << "' does not exist or cannot be read.\n";
    return EXIT_FAILURE;
  }
  // open input file stream
  std::ifstream infile(input_file);
  if (!infile) {
    std::cerr << "Error: Input file '" << input_file << "' does not exist.\n";
    return EXIT_FAILURE;
  }

  // having string from the input file as a big string
  std::stringstream ss;
  ss << infile.rdbuf();
  std::string content =
      ss.str(); // now all original contents is in this "content"
  infile.close();

  // BY condition
  std::string redacted_content;
  if (!replace_numbers_flag && replace_dates_flag) {
    // condition 1
    redacted_content = tr.redact1(content);

  } else if (replace_numbers_flag && !replace_dates_flag) {
    // condition 2
    redacted_content = tr.redact2(content);

  } else if (!replace_numbers_flag && !replace_dates_flag) {
    // condition 3
    redacted_content = tr.redact3(content);

  } else {
    // condition 4(replace all)
    redacted_content = tr.redact4(content);
  }

  std::string output_file = input_file + ".redacted";
  // open output file stream
  std::ofstream outfile(output_file);
  if (!outfile) {
    std::cerr << "Error: Could not create output file " << output_file << "\n";
    return EXIT_FAILURE;
  }

  outfile << redacted_content;
  outfile.close();

  std::cout << "Success: Redacted text saved to " << output_file << "\n";

  return EXIT_SUCCESS;
}