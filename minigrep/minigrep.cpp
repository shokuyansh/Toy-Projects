#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <filename> <keyword>\n" << std::endl;
    return 1;
  }

  std::ifstream inputfile(argv[1]);

  if (!inputfile.is_open()) {
    std::cerr << "Error opening file!" << std::endl;
    return 1;
  }

  std::string line;
  unsigned int line_num = 1;
  unsigned int match_count = {};
  std::string keyword = argv[2];
  while (std::getline(inputfile, line)) {
    if (line.find(keyword) != std::string::npos) {
      std::cout << line_num << ". " << line << std::endl;
      ++match_count;
    }
    ++line_num;
  }
  if (match_count == 0)
    std::cout << "No match found" << std::endl;
  else
    std::cout << match_count << " matches found" << std::endl;
  return 0;
}
