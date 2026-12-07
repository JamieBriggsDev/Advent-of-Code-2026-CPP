#pragma once

typedef long long ScreenValue;


class Screen {
private:
  ScreenValue displayValue = 0;

public:
  void reset() { this->displayValue = 0; }

  ScreenValue getDisplay() { return this->displayValue; }

  void setDisplay(ScreenValue newValue) { 
    if(newValue < 10000){
      this->displayValue = newValue; }
    }
};
