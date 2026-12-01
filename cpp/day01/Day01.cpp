#include "day01/Day01.h"
#include <cstdlib>
#include <print>
#include <set>
#include <string>

using namespace std;

namespace aoc {

  Answer Day01::partOne([[maybe_unused]] const Input &input) {
    std::println(stderr, "line count: {}", input.lines().size());

    map<long, long> occurances;

    for (const auto &row: input.lines()) {
      auto value = strtol(row.c_str(), NULL, 10);
      // Count occurance
      ++occurances[value];
    }

    // Find top three occurrances
    vector<pair<long, long>> items(occurances.begin(), occurances.end());
    size_t n = std::min(3ul, items.size());
    std::partial_sort(items.begin(), items.begin() + n, items.end(),
                      [](const auto &a, const auto &b) { return a.second > b.second; });

    long sum = 0;
    for (size_t i = 0; i < n; ++i) {
      sum += items[i].second;
    }
    return sum;
  }

  Answer Day01::partTwo([[maybe_unused]] const Input &input) { return "TODO"; }

  REGISTER_DAY(1, Day01)

} // namespace aoc
