#pragma once

#include "day05/microwave/Screen.h"

class MicrowaveButton {
public:
  virtual void process(Screen &screen) const = 0;
  virtual ~MicrowaveButton() = default;
};

class AppendButton : public MicrowaveButton {
private:
  const int appendValue;

public:
  explicit AppendButton(int input) : appendValue(input) {}
  void process(Screen &screen) const;
  [[nodiscard]] int getValue() const{
    return this->appendValue;
  }
};

class MultiplyButton : public MicrowaveButton {
private:
  const int multiplyValue;

public:
  explicit MultiplyButton(int input) : multiplyValue(input) {}
  void process(Screen &screen) const;
  [[nodiscard]] int getValue() const{
    return this->multiplyValue;
  }
};

class DivideButton : public MicrowaveButton {
private:
  const int divideValue;

public:
  explicit DivideButton(int input) : divideValue(input) {}
  void process(Screen &screen) const;
  [[nodiscard]] int getValue() const{
    return this->divideValue;
  }
};

class ReplaceAllButton : public MicrowaveButton {
private:
  const char target, value;

public:
  ReplaceAllButton(int target, int value) :
      target(target + '0'), value(value + '0') {}
  void process(Screen &screen) const;
  [[nodiscard]] char getTarget() const{
    return this->target;
  }
  [[nodiscard]] char getValue() const{
    return this->value;
  }
};

class OctalButton : public MicrowaveButton {
public:
  void process(Screen &screen) const;
};

class BackspaceButton : public MicrowaveButton {
public:
  void process(Screen &screen) const;
};
