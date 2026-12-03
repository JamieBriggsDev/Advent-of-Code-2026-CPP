#pragma once
#include <string>
#include <vector>
#include <sstream>

class TestUtils {
public:
  static std::vector<std::string> convertToVector(const std::string &input) {
    std::vector<std::string> result;
    std::stringstream ss(input);
    std::string line;

    while (std::getline(ss, line)) {
      result.push_back(line);
    }

    return result;
  }
};
