#include "day05/Day05.h"
#include <memory>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "day05/microwave/MicrowaveButton.h"
#include "day05/microwave/MicrowaveButtonSimpleFactory.h"

namespace aoc {

  namespace {

    constexpr ScreenValue maxDisplay = 9999;

    std::vector<std::string> split(const std::string &s) {
      std::istringstream iss(s);
      std::vector<std::string> tokens;
      std::string word;
      while (iss >> word) {
        tokens.push_back(word);
      }
      return tokens;
    }

    std::vector<std::unique_ptr<MicrowaveButton>> parseButtons(const Input &input) {
      std::vector<std::unique_ptr<MicrowaveButton>> buttons;
      const auto &lines = input.lines();
      if (lines.empty()) {
        return buttons;
      }
      for (const auto &raw : split(lines[0])) {
        buttons.push_back(MicrowaveButtonSimpleFactory::create(raw));
      }
      return buttons;
    }

    ScreenValue press(const MicrowaveButton &button, ScreenValue value) {
      Screen screen;
      screen.setDisplay(value);
      button.process(screen);
      return screen.getDisplay();
    }

    // Sums every distinct display value reachable from 0,
    // optionally within a limited number of presses.
    long long sumReachableValues(const Input &input,
                                 std::optional<std::size_t> maxPresses = std::nullopt) {
      const auto buttons = parseButtons(input);

      std::vector<bool> seen(maxDisplay + 1, false);
      std::queue<std::pair<ScreenValue, std::size_t>> queue;  // value, presses used

      seen[0] = true;
      queue.emplace(0, 0);
      long long total = 0;

      while (!queue.empty()) {
        const auto [value, presses] = queue.front();
        queue.pop();
        total += value;

        if (maxPresses && presses == *maxPresses) {
          continue;
        }

        for (const auto &button : buttons) {
          const ScreenValue next = press(*button, value);
          if (!seen[next]) {
            seen[next] = true;
            queue.emplace(next, presses + 1);
          }
        }
      }

      return total;
    }

  } // namespace

  Answer Day05::partOne(const Input &input) { return sumReachableValues(input, 3); }

  Answer Day05::partTwo(const Input &input) { return sumReachableValues(input); }

  REGISTER_DAY(5, Day05)

} // namespace aoc