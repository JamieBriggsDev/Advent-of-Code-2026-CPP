#include "MicrowaveButtonPermutationFinder.h"

std::vector<std::vector<MicrowaveButton*>>
  MicrowaveButtonPermutationFinder::findAllPermutations(
    const std::vector<std::unique_ptr<MicrowaveButton>>& buttons,
    std::size_t maxLength) {
  std::vector<std::vector<MicrowaveButton*>> result;

  // Add zero button presses
  result.emplace_back();

  std::size_t previousLevelStart = 0;
  for (std::size_t length = 1; length <= maxLength; ++length) {
    const std::size_t previousLevelEnd = result.size();

    for (std::size_t i = previousLevelStart; i < previousLevelEnd; ++i) {
      for (const auto& button : buttons) {
        auto next = result[i];  // copy first: push_back below may reallocate
        next.push_back(button.get());
        result.push_back(std::move(next));
      }
    }

    previousLevelStart = previousLevelEnd;
  }

  return result;
}