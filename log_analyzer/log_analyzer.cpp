#include <fstream>
#include <iostream>
#include <string>
#include <vector>
int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage : " << argv[0] << " <filename>";
    return 1;
  }

  std::ifstream inputfile(argv[1]);
  if (!inputfile) {
    std::cerr << "Error: Opening file!" << std::endl;
    return 1;
  }
  std::string line;
  int info_count = {};
  int error_count = {};
  int warning_count = {};
  std::vector<std::string> errors;
  unsigned int line_num = 1;
  while (std::getline(inputfile, line)) {
    if (line.starts_with("INFO"))
      ++info_count;
    else if (line.starts_with("ERROR")) {
      ++error_count;
      errors.push_back(std::to_string(line_num) + " ) " + line);
    } else if (line.starts_with("WARNING"))
      ++warning_count;
    std::cout << line_num << " ) " << line << std::endl;
    ++line_num;
  }
  std::cout << "\nResults : \n";
  std::cout << "INFO Count: " << info_count << "\n";
  std::cout << "ERROR Count: " << error_count << "\n";
  std::cout << "WARNING Count: " << warning_count << "\n";
  std::cout << "\n Errors: " << std::endl;
  for (const auto &e : errors) {
    std::cout << e << std::endl;
  }
  return 0;
}
