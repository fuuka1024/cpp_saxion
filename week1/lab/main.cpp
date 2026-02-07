#include <iostream>

int main(int argc, char *argv[]) {
  int sum_single = 0;
  int sum_double = 0;
  int sum_other = 0;

  if (argv[1] == NULL) {
    std::cout << "No arguments";
  }

  std::cout << "The command line argument are: \n";
  for (int i = 1; i < argc; i++) {
    std::string str = argv[i];
    if (str.starts_with("-") && !str.starts_with("--")) {
      std::cout << str << std::endl;
      sum_single += 1;
    }
  }

  for (int i = 1; i < argc; i++) {
    std::string str = argv[i];
    if (str.starts_with("--")) {
      std::cout << str << std::endl;
      sum_double += 1;
    }
  }

  for (int i = 1; i < argc; i++) {
    std::string str = argv[i];
    if (!str.starts_with("-")) {
      std::cout << str << std::endl;
      sum_other++;
    }
  }

  std::cout << sum_single << " " << sum_double << " " << sum_other << std::endl;

  return 0;
}