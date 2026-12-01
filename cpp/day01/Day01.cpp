#include "day01/Day01.h"
#include <cstdlib>
#include <print>
#include <string>

using namespace std;

namespace aoc {

  auto getAllOccurances([[maybe_unused]] const Input &input) {
    std::println(stderr, "line count: {}", input.lines().size());

    map<long, long> occurances;

    for (const auto &row: input.lines()) {
      auto value = strtol(row.c_str(), NULL, 10);
      // Count occurance
      ++occurances[value];
    }
    return occurances;
  }

  Answer Day01::partOne([[maybe_unused]] const Input &input) {
    std::println(stderr, "line count: {}", input.lines().size());

    auto occurances = getAllOccurances(input);

    // Find top three occurrances
    vector<pair<long, long>> items(occurances.begin(), occurances.end());
    size_t n = std::min(3ul, items.size());
    std::partial_sort(items.begin(), items.begin() + n, items.end(),
                      [](const auto &a, const auto &b) { return a.second > b.second; });

    return items[0].first * items[1].first * items[2].first;
  }

  Answer Day01::partTwo([[maybe_unused]] const Input &input) {
    std::println(stderr, "line count: {}", input.lines().size());

    auto occurances = getAllOccurances(input);

    // Find top three occurrances
    vector<pair<long, long>> items(occurances.begin(), occurances.end());
    size_t n = std::min(3ul, items.size());
    std::partial_sort(items.begin(), items.begin() + n, items.end(),
                      [](const auto &a, const auto &b) { return a.second < b.second; });

    return items[0].first * items[1].first * items[2].first;
  }

  REGISTER_DAY(1, Day01)

} // namespace aoc
