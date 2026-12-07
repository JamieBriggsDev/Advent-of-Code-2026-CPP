#include "MicrowaveButton.h"
#include <algorithm>
#include <string>

void AppendButton::process(Screen &screen) const {
  auto currentScreen = screen.getDisplay();
  auto newValue = (currentScreen * 10) + this->appendValue;
  screen.setDisplay(newValue);
}
void MultiplyButton::process(Screen &screen) const {
  auto currentScreen = screen.getDisplay();
  auto newValue = currentScreen * this->multiplyValue;
  screen.setDisplay(newValue);
}
void DivideButton::process(Screen &screen) const {
  auto currentScreen = screen.getDisplay();
  auto newValue = currentScreen / this->divideValue;
  screen.setDisplay(newValue);
}
void ReplaceAllButton::process(Screen &screen) const {
  std::string s = std::to_string(screen.getDisplay());
  std::replace(s.begin(), s.end(), this->target, this->value);
  screen.setDisplay(stoll(s));
}
void OctalButton::process(Screen &screen) const {
  auto n = screen.getDisplay();
  bool negative = n < 0;
  if (negative)
    n = -n;

  long long result = 0;
  long long place = 1; // 1, 10, 100, ...
  while (n > 0) {
    result += (n % 8) * place;
    n /= 8;
    place *= 10;
  }
  screen.setDisplay(negative ? -result : result);
}
void BackspaceButton::process(Screen &screen) const {
  // Less than 10 will just result in 0
  if (screen.getDisplay() >= 10L) {
    std::string s = std::to_string(screen.getDisplay());
    std::string removedLast = s.substr(0, s.size() - 1);
    screen.setDisplay(std::stoll(removedLast));
  } else {
    screen.setDisplay(0l);
  }
}
