#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <filename>\n";
    return 1;
  }

  std::ifstream inputfile(argv[1]);

  if (!inputfile.is_open()) {
    std::cerr << "Error opening file!" << std::endl;
    return 1;
  }

  std::string line;
  std::getline(inputfile, line);
  int total = {};
  std::map<std::string, int> exp_for_cat;
  while (std::getline(inputfile, line)) {
    std::stringstream ss(line);
    std::string date;
    std::string category;
    std::string amount;
    int num_amount = {};

    std::getline(ss, date, ',');
    std::getline(ss, category, ',');
    // std::getline(ss, amount, ',');
    if (ss >> num_amount) {

      /*std::cout << "Date : " << date << " | ";
      std::cout << "category : " << category << " | ";
      std::cout << "Amount : " << amount << std::endl;
      */
      // int num_amount = std::stoi(amount);
      exp_for_cat[category] += num_amount;
      total += num_amount;
    }
  }
  std::cout << "By category : " << std::endl;
  for (const auto &c : exp_for_cat) {
    std::cout << c.first << " : " << c.second << "\n";
  }
  std::cout << "\nTotal : " << total;
  return 0;
}
