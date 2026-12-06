#include "day05/Day05.h"
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include "day05/microwave/MicrowaveButton.h"
#include "day05/microwave/MicrowaveButtonSimpleFactory.h"
#include "day05/microwave/MicrowaveButtonPermutationFinder.h"

namespace aoc {

  std::vector<std::string> split(const std::string &s) {
    std::istringstream iss(s);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
      tokens.push_back(word);
    }
    return tokens;
  }

  Answer Day05::partOne([[maybe_unused]] const Input &input) {
    std::vector<std::unique_ptr<MicrowaveButton>> microwaveButtons;
    auto buttonsRaw = split(input.lines()[0]);
    microwaveButtons.reserve(buttonsRaw.size());
    for (const auto& buttonRaw: buttonsRaw) {
      microwaveButtons.push_back(
        MicrowaveButtonSimpleFactory::create(buttonRaw));
    }

    auto permutations = MicrowaveButtonPermutationFinder::findAllPermutations(microwaveButtons, 3);
    
    ScreenValue result = 0;
    std::vector<std::pair<ScreenValue, std::vector<MicrowaveButton*>>> results;
    std::set<ScreenValue> uniqueScreenValues;
    for(auto permutation : permutations){
      Screen screen;
      for(auto button : permutation){
        button->process(screen);
      }
      uniqueScreenValues.emplace(screen.getDisplay());
      results.emplace_back(std::make_pair(screen.getDisplay(), permutation));
      screen.reset();
    }

    for(auto unique : uniqueScreenValues){
      result += unique;
    }


    return result;
  }

  Answer Day05::partTwo([[maybe_unused]] const Input &input) { return "TODO"; }

  REGISTER_DAY(5, Day05)

} // namespace aoc
